#include "control.h"

#include <Arduino.h>
#include <math.h>

#include "battery.h"
#include "config.h"
#include "rclink.h"
#include "rc_protocol.h"
#include "storage.h"
#include "ui.h"

namespace control {

static JoyC* joyc = nullptr;
static State st = DISARMED;
static float thr = 0, str = 0;
static float escCur = rc::PULSE_NEUTRAL, servoCur = rc::PULSE_NEUTRAL;
static uint16_t escOut = rc::PULSE_NEUTRAL, servoOut = rc::PULSE_NEUTRAL;
static uint8_t lastBtn = 0;
static uint32_t leftSince = 0, stateMs = 0;
static bool leftConsumed = false;

static float normalize(int raw, int mn, int c, int mx) {
  float v = 0;
  if (raw >= c) {
    if (mx > c) v = float(raw - c) / float(mx - c);
  } else {
    if (c > mn) v = float(raw - c) / float(c - mn);
  }
  return constrain(v, -1.0f, 1.0f);
}

static float deadband(float v, float db) {
  float a = fabsf(v);
  if (a <= db) return 0;
  a = (a - db) / (1.0f - db);
  return v < 0 ? -a : a;
}

static float slew(float cur, float target, float maxStep) {
  if (maxStep <= 0) return target;
  return cur + constrain(target - cur, -maxStep, maxStep);
}

static uint16_t clampPulse(float us) {
  return (uint16_t)constrain(lroundf(us), (long)rc::PULSE_MIN, (long)rc::PULSE_MAX);
}

static void setState(State s, uint32_t now) {
  st = s;
  stateMs = now;
}

static void readInputs() {
  const SysConfig& s = storage::sys;
  const Profile& p = storage::active();
  thr = deadband(normalize(joyc->reg(IDX_THROTTLE), s.thr_min, s.thr_center, s.thr_max),
                 p.esc_deadband / 100.0f);
  str = deadband(normalize(joyc->reg(IDX_STEER), s.str_min, s.str_center, s.str_max),
                 s.str_deadband / 100.0f);
}

static void mix() {
  const Profile& p = storage::active();
  // Dirección: inversión, expo, límites asimétricos, velocidad de giro.
  float s = p.servo_invert ? -str : str;
  float e = p.servo_expo / 100.0f;
  s = s * (1.0f - e) + s * s * s * e;
  float servoTarget = p.servo_center + p.servo_trim + (s >= 0 ? s * p.servo_right : s * p.servo_left);
  servoCur = slew(servoCur, servoTarget, p.servo_speed);
  servoOut = clampPulse(servoCur);

  // Motor: potencia máxima por sentido y rampas. Neutro salvo armado.
  float t = p.esc_invert ? -thr : thr;
  float escTarget = p.esc_neutral + (t >= 0 ? t * 5.0f * p.esc_fwd : t * 5.0f * p.esc_rev);
  if (st != ARMED) {
    escCur = p.esc_neutral;
  } else {
    float n = p.esc_neutral;
    bool accel = fabsf(escTarget - n) > fabsf(escCur - n) && (escTarget - n) * (escCur - n) >= 0;
    escCur = slew(escCur, escTarget, accel ? p.esc_ramp_acc : p.esc_ramp_brk);
  }
  escOut = clampPulse(escCur);
}

static void stateMachine(uint32_t now) {
  const uint8_t btn = joyc->ok() ? joyc->buttons() : 0;
  const bool left = btn & BTN_MASK_LEFT;
  const bool rightPressed = (btn & BTN_MASK_RIGHT) && !(lastBtn & BTN_MASK_RIGHT);
  lastBtn = btn;

  const bool valid = joyc->ok();
  const bool linked = rclink::linked(now);
  const bool batCrit = battery::txPresent() && battery::txMv() < VBAT_CRIT_MV;

  // Desarmado inmediato con el pulsador derecho, desde cualquier pantalla.
  if (rightPressed && (st == ARMED || st == ARM_PENDING)) {
    setState(DISARMED, now);
    ui::toast("DESARMADO");
  }

  if (!left) {
    leftSince = 0;
    leftConsumed = false;
  } else if (!leftSince) {
    leftSince = now;
  }

  switch (st) {
    case DISARMED:
      if (left && !leftConsumed && now - leftSince >= ARM_HOLD_MS) {
        leftConsumed = true;
        if (!ui::onHome()) ui::toast("Armar desde inicio");
        else if (!linked) ui::toast("Sin enlace");
        else if (!valid) ui::toast("Error JoyC");
        else if (thr != 0) ui::toast("Acelerador a neutro");
        else if (batCrit) ui::toast("Bateria TX critica");
        else setState(ARM_PENDING, now);
      }
      break;
    case ARM_PENDING:
      if (!linked || !valid || thr != 0) {
        setState(DISARMED, now);
        ui::toast("Armado cancelado");
      } else if (rclink::rxArmed(now)) {
        setState(ARMED, now);
        ui::toast("ARMADO");
      } else if (now - stateMs > ARM_ACK_TIMEOUT_MS) {
        setState(DISARMED, now);
        ui::toast("Receptor no confirma");
      }
      break;
    case ARMED:
      if (!valid || !linked || (rclink::telemetryFresh(now) && !rclink::rxArmed(now))) {
        setState(FAILSAFE, now);
      } else if (batCrit) {
        setState(DISARMED, now);
        ui::toast("Bateria TX critica");
      }
      break;
    case FAILSAFE:
      // Sin rearmado automático: al recuperar, queda desarmado.
      if (valid && linked && !rclink::rxArmed(now)) {
        setState(DISARMED, now);
        ui::toast("Recuperado: desarmado");
      }
      break;
  }
}

static void leds(uint32_t now) {
  uint8_t r = 0, g = 0, b = 0;
  const bool blink = (now / 250) & 1;
  if (st == FAILSAFE || linkLost(now)) {
    if (blink) r = 255;
  } else if (st == ARM_PENDING) {
    if (blink) r = g = 255;
  } else if (st == ARMED) {
    g = 255;
  } else if (rclink::scanning()) {
    if (blink) b = 255;
  } else if (rclink::linked(now)) {
    b = 255;
  }
  const uint16_t k = constrain(storage::sys.rgb_brightness, 0, 100);
  joyc->setRgb(r * k / 100, g * k / 100, b * k / 100);
}

void begin(JoyC* joy) { joyc = joy; }

void tick(uint32_t now) {
  joyc->poll();
  if (joyc->ok()) readInputs();
  else thr = str = 0;
  stateMachine(now);
  mix();
  const Profile& p = storage::active();
  const bool want = st == ARM_PENDING || st == ARMED;
  rclink::sendControl(escOut, servoOut, p.esc_neutral, clampPulse(p.servo_center + p.servo_trim), want);
  leds(now);
}

State state() { return st; }
const char* stateName() {
  switch (st) {
    case ARM_PENDING: return "ARMANDO";
    case ARMED: return "ARMADO";
    case FAILSAFE: return "FAILSAFE";
    default: return "DESARMADO";
  }
}
uint16_t escUs() { return escOut; }
uint16_t servoUs() { return servoOut; }
float throttle() { return thr; }
float steer() { return str; }
bool inputValid() { return joyc && joyc->ok(); }
uint8_t buttons() { return lastBtn; }

uint8_t armHoldPercent(uint32_t now) {
  if (st != DISARMED || !leftSince || leftConsumed) return 0;
  return (uint8_t)min<uint32_t>(100, (now - leftSince) * 100 / ARM_HOLD_MS);
}

bool linkLost(uint32_t now) { return rclink::bound() && rclink::everLinked() && !rclink::linked(now); }

}  // namespace control
