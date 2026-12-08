#include "nav.h"

#include <Arduino.h>
#include <math.h>

#include "config.h"
#include "control.h"

namespace nav {

static int32_t steps = 0;
static Button pending = BTN_NONE;
static bool valueMode = false;

// Pasos con repetición: primer paso al cruzar el umbral, luego repetición que
// se acelera con la deflexión. Volver por debajo de NAV_RELEASE para rearmar.
static int8_t heldDir = 0;
static uint32_t nextRepeat = 0;

// Pulsador derecho: solo cuenta si la pulsación empezó estando desarmado
// (la misma tecla desarma: soltarla no debe abrir el menú).
static bool btnDown = false, btnValid = false, longFired = false;
static uint32_t pressMs = 0;

void setValueMode(bool value) { valueMode = value; }

static void axisStep(uint32_t now, bool active) {
  float v = 0;
  if (active) {
    const float up = NAV_INVERT_Y ? -control::throttle() : control::throttle();
    const float right = control::steer();
    // Eje dominante. Vertical: en listas, bajar = siguiente; en valores, subir = más.
    if (fabsf(up) >= fabsf(right)) v = valueMode ? up : -up;
    else v = right;
  }
  const float a = fabsf(v);
  const int8_t dir = a >= NAV_THRESHOLD ? (v > 0 ? 1 : -1) : 0;
  if (a < NAV_RELEASE || (dir && dir != heldDir && heldDir)) heldDir = 0;
  if (!dir) return;
  if (!heldDir) {
    heldDir = dir;
    steps += dir;
    nextRepeat = now + NAV_REPEAT_DELAY_MS;
  } else if ((int32_t)(now - nextRepeat) >= 0) {
    steps += dir;
    nextRepeat = now + (a >= NAV_FAST ? NAV_REPEAT_FAST_MS : NAV_REPEAT_MS);
  }
}

void poll(uint32_t now) {
  const bool disarmed = control::state() == control::DISARMED;
  const bool valid = control::inputValid();
  axisStep(now, disarmed && valid);

  const bool down = valid && (control::buttons() & BTN_MASK_RIGHT);
  if (down && !btnDown) {
    btnDown = true;
    btnValid = disarmed;
    longFired = false;
    pressMs = now;
  } else if (!down && btnDown) {
    btnDown = false;
    if (btnValid && !longFired && now - pressMs >= 30) pending = BTN_SHORT;
  }
  if (btnDown && btnValid && !longFired && now - pressMs >= LONG_PRESS_MS) {
    longFired = true;
    pending = BTN_LONG;  // se dispara mientras se mantiene pulsado
  }
  if (!disarmed) {  // al armar se descarta todo lo pendiente
    steps = 0;
    pending = BTN_NONE;
    btnValid = false;
  }
}

int32_t takeDetents() {
  const int32_t d = steps;
  steps = 0;
  return d;
}

Button takeButton() {
  const Button b = pending;
  pending = BTN_NONE;
  return b;
}

}  // namespace nav
