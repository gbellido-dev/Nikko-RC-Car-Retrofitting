#include "ui.h"

#include <Arduino.h>
#include <U8g2lib.h>
#include <stddef.h>

#include "battery.h"
#include "config.h"
#include "control.h"
#include "nav.h"
#include "joyc.h"
#include "rclink.h"
#include "radio.h"
#include "storage.h"

namespace ui {

static U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE, PIN_SCL, PIN_SDA);
static const uint8_t* const FONT = u8g2_font_6x10_tf;
static const uint8_t* const BIG = u8g2_font_10x20_tf;
static JoyC* joyc = nullptr;

enum Screen : uint8_t { HOME, MENU, EDIT, PROFILES, NAME, SCAN, CALIB, MONITOR, STATS, CONFIRM };
static Screen scr = HOME;

static uint8_t pushIdx = 8;
static uint32_t lastFrame = 0, lastInput = 0;
static bool asleep = false;
static int16_t contrastApplied = -1;
static char toastMsg[24];
static uint32_t toastUntil = 0;

// ---------------------------------------------------------------- menús ---
enum Kind : uint8_t { K_SUB, K_INT, K_BOOL, K_ENUM, K_ACT };
enum Tgt : uint8_t { T_NONE, T_PROF, T_SYS };
struct Item {
  const char* label;
  Kind kind;
  uint8_t sub;
  Tgt tgt;
  uint16_t off;
  int16_t mn, mx, st;
  const char* unit;
  const char* zero;  // texto para el valor 0 (p. ej. "Off")
  const char* const* names;
  void (*act)();
};
enum MenuId : uint8_t { M_MAIN, M_VEH, M_PAIR, M_SERVO, M_ESC, M_JOY, M_BAT, M_SYS };

static const char* const BOOL_NAMES[] = {"No", "Sí"};
static const char* const CHEM_NAMES[] = {"NiMH", "LiPo"};

#define SUB(l, m) Item{l, K_SUB, m, T_NONE, 0, 0, 0, 0, nullptr, nullptr, nullptr, nullptr}
#define ACT(l, f) Item{l, K_ACT, 0, T_NONE, 0, 0, 0, 0, nullptr, nullptr, nullptr, f}
#define PINT(l, f, mn, mx, st, u, z) \
  Item{l, K_INT, 0, T_PROF, (uint16_t)offsetof(Profile, f), mn, mx, st, u, z, nullptr, nullptr}
#define SINT(l, f, mn, mx, st, u, z) \
  Item{l, K_INT, 0, T_SYS, (uint16_t)offsetof(SysConfig, f), mn, mx, st, u, z, nullptr, nullptr}
#define PBOOL(l, f) \
  Item{l, K_BOOL, 0, T_PROF, (uint16_t)offsetof(Profile, f), 0, 1, 1, nullptr, nullptr, nullptr, nullptr}
#define PENUM(l, f, names, n) \
  Item{l, K_ENUM, 0, T_PROF, (uint16_t)offsetof(Profile, f), 0, n - 1, 1, nullptr, nullptr, names, nullptr}

static void actProfiles();
static void actRename();
static void actResetProfile();
static void actScan();
static void actUnbind();
static void actStats();
static void actCalib();
static void actMonitor();
static void actVersion();
static void actFactory();

static const Item MAIN_ITEMS[] = {
    SUB("Vehículo", M_VEH),    SUB("Emparejar", M_PAIR), SUB("Dirección", M_SERVO),
    SUB("Motor", M_ESC),       SUB("JoyC", M_JOY),       SUB("Batería", M_BAT),
    SUB("Sistema", M_SYS),
};
static const Item VEH_ITEMS[] = {
    ACT("Seleccionar", actProfiles),
    ACT("Renombrar", actRename),
    ACT("Restablecer ajustes", actResetProfile),
};
static const Item PAIR_ITEMS[] = {
    ACT("Buscar receptores", actScan),
    ACT("Desvincular", actUnbind),
    ACT("Estadísticas", actStats),
};
static const Item SERVO_ITEMS[] = {
    PINT("Trim", servo_trim, -150, 150, 5, "us", nullptr),
    PINT("Centro", servo_center, 1300, 1700, 5, "us", nullptr),
    PINT("Límite izq.", servo_left, 0, 500, 10, "us", nullptr),
    PINT("Límite der.", servo_right, 0, 500, 10, "us", nullptr),
    PBOOL("Invertir", servo_invert),
    PINT("Expo", servo_expo, 0, 100, 5, "%", nullptr),
    PINT("Vel. giro", servo_speed, 0, 200, 5, "us", "Máx"),
};
static const Item ESC_ITEMS[] = {
    PINT("Potencia adel.", esc_fwd, 0, 100, 5, "%", nullptr),
    PINT("Potencia atrás", esc_rev, 0, 100, 5, "%", nullptr),
    PBOOL("Invertir", esc_invert),
    PINT("Neutro", esc_neutral, 1400, 1600, 5, "us", nullptr),
    PINT("Rampa acel.", esc_ramp_acc, 0, 100, 1, "us", "Off"),
    PINT("Rampa freno", esc_ramp_brk, 0, 100, 1, "us", "Off"),
    PINT("Zona muerta", esc_deadband, 0, 20, 1, "%", nullptr),
};
static const Item JOY_ITEMS[] = {
    ACT("Calibrar palancas", actCalib),
    SINT("Zona muerta dir.", str_deadband, 0, 20, 1, "%", nullptr),
    ACT("Monitor I2C", actMonitor),
};
static const Item BAT_ITEMS[] = {
    PENUM("Química RX", rx_chem, CHEM_NAMES, 2),
    PINT("Celdas RX", rx_cells, 1, 10, 1, "", nullptr),
    SINT("Ajuste ADC TX", vbat_cal, 900, 1100, 2, "", nullptr),
};
static const Item SYS_ITEMS[] = {
    SINT("Contraste", oled_contrast, 10, 100, 10, "%", nullptr),
    SINT("Brillo RGB", rgb_brightness, 0, 100, 10, "%", "Off"),
    SINT("Apagar pantalla", screen_timeout, 0, 300, 10, "s", "Nunca"),
    ACT("Versión", actVersion),
    ACT("Restaurar fábrica", actFactory),
};

struct Menu {
  const char* title;
  const Item* items;
  uint8_t n;
};
#define N(a) (uint8_t)(sizeof(a) / sizeof(a[0]))
static const Menu MENUS[] = {
    {"MENÚ", MAIN_ITEMS, N(MAIN_ITEMS)},     {"VEHÍCULO", VEH_ITEMS, N(VEH_ITEMS)},
    {"EMPAREJAR", PAIR_ITEMS, N(PAIR_ITEMS)}, {"DIRECCIÓN", SERVO_ITEMS, N(SERVO_ITEMS)},
    {"MOTOR", ESC_ITEMS, N(ESC_ITEMS)},       {"JOYC", JOY_ITEMS, N(JOY_ITEMS)},
    {"BATERÍA", BAT_ITEMS, N(BAT_ITEMS)},     {"SISTEMA", SYS_ITEMS, N(SYS_ITEMS)},
};

struct Level {
  uint8_t menu, cursor, top;
};
static Level stack[4];
static int depth = -1;

static const Item* editItem = nullptr;
static int16_t editBackup = 0;
static int listCursor = 0;  // listas: perfiles, búsqueda

static char nameBuf[NAME_LEN + 1];
static int namePos = 0;
static const char CHARSET[] = " ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_";

static int calStage = 0;
static int16_t calThr[2], calStr[2];  // min, max

static const char* confirmTitle = "";
static void (*confirmFn)() = nullptr;
static bool confirmYes = false;

// ------------------------------------------------------------- utilidades ---
static int16_t* valuePtr(const Item& it) {
  uint8_t* base = it.tgt == T_PROF ? (uint8_t*)&storage::active() : (uint8_t*)&storage::sys;
  return (int16_t*)(base + it.off);
}

static void formatValue(const Item& it, int16_t v, char* buf, size_t n) {
  if (it.kind == K_BOOL) snprintf(buf, n, "%s", BOOL_NAMES[v ? 1 : 0]);
  else if (it.kind == K_ENUM) snprintf(buf, n, "%s", it.names[constrain(v, it.mn, it.mx)]);
  else if (v == 0 && it.zero) snprintf(buf, n, "%s", it.zero);
  else snprintf(buf, n, "%d%s", v, it.unit ? it.unit : "");
}

static void saveItem(const Item& it) {
  if (it.tgt == T_PROF) storage::saveActive();
  else if (it.tgt == T_SYS) storage::saveSys();
}

static void openMenu(uint8_t m) {
  if (depth < 3) depth++;
  stack[depth] = {m, 0, 0};
  scr = MENU;
}

static void backToMenu() { scr = depth >= 0 ? MENU : HOME; }

static void confirm(const char* title, void (*fn)()) {
  confirmTitle = title;
  confirmFn = fn;
  confirmYes = false;
  scr = CONFIRM;
}

void toast(const char* msg) {
  snprintf(toastMsg, sizeof(toastMsg), "%s", msg);
  toastUntil = millis() + TOAST_MS;
  lastInput = millis();  // despierta la pantalla
}

bool onHome() { return scr == HOME; }

// --------------------------------------------------------------- acciones ---
static void actProfiles() {
  listCursor = storage::sys.active_profile;
  scr = PROFILES;
}
static void actRename() {
  memset(nameBuf, ' ', NAME_LEN);
  nameBuf[NAME_LEN] = 0;
  const char* n = storage::active().name;
  memcpy(nameBuf, n, strnlen(n, NAME_LEN));
  namePos = 0;
  scr = NAME;
}
static void actResetProfile() {
  confirm("RESTABLECER", [] {
    Profile& p = storage::active();
    Profile keep = p;  // conserva nombre y vinculación
    storage::resetProfile(storage::sys.active_profile);
    memcpy(p.name, keep.name, sizeof(p.name));
    memcpy(p.peer, keep.peer, sizeof(p.peer));
    p.bound = keep.bound;
    storage::saveActive();
    toast("Ajustes restablecidos");
  });
}
static void actScan() {
  listCursor = 0;
  rclink::clearBindState();
  rclink::startScan();
  scr = SCAN;
}
static void actUnbind() {
  if (!rclink::bound()) toast("No vinculado");
  else confirm("DESVINCULAR", [] { rclink::unbind(); toast("Desvinculado"); });
}
static void actStats() { scr = STATS; }
static void actCalib() {
  calStage = 0;
  calThr[0] = calThr[1] = joyc->reg(IDX_THROTTLE);
  calStr[0] = calStr[1] = joyc->reg(IDX_STEER);
  scr = CALIB;
}
static void actMonitor() { scr = MONITOR; }
static void actVersion() { toast("Firmware " FW_VERSION); }
static void actFactory() {
  confirm("FÁBRICA", [] {
    storage::factoryReset();
    rclink::onProfileChanged();
    toast("Restaurado");
  });
}

// ---------------------------------------------------------------- entrada ---
static void handleInput(int32_t d, nav::Button b) {
  switch (scr) {
    case HOME:
      if (b == nav::BTN_SHORT) {
        if (control::state() != control::DISARMED) toast("Desarma primero");
        else openMenu(M_MAIN);
      }
      break;

    case MENU: {
      Level& L = stack[depth];
      const Menu& m = MENUS[L.menu];
      if (d) L.cursor = constrain((int)L.cursor + d, 0, m.n - 1);
      if (L.cursor < L.top) L.top = L.cursor;
      if (L.cursor >= L.top + 4) L.top = L.cursor - 3;
      if (b == nav::BTN_SHORT) {
        const Item& it = m.items[L.cursor];
        if (it.kind == K_SUB) openMenu(it.sub);
        else if (it.kind == K_ACT) it.act();
        else {
          editItem = &it;
          editBackup = *valuePtr(it);
          scr = EDIT;
        }
      } else if (b == nav::BTN_LONG) {
        depth--;
        backToMenu();
      }
      break;
    }

    case EDIT: {
      const Item& it = *editItem;
      int16_t* v = valuePtr(it);  // se aplica en vivo
      if (d) {
        if (it.kind == K_BOOL) *v = d > 0 ? 1 : 0;
        else *v = constrain((int)*v + d * it.st, it.mn, it.mx);
      }
      if (b == nav::BTN_SHORT) {
        saveItem(it);
        toast("Guardado");
        scr = MENU;
      } else if (b == nav::BTN_LONG) {
        *v = editBackup;
        scr = MENU;
      }
      break;
    }

    case PROFILES:
      if (d) listCursor = constrain(listCursor + d, 0, NUM_PROFILES - 1);
      if (b == nav::BTN_SHORT) {
        storage::sys.active_profile = listCursor;
        storage::saveSys();
        rclink::onProfileChanged();
        toast(storage::active().name);
        scr = MENU;
      } else if (b == nav::BTN_LONG) {
        scr = MENU;
      }
      break;

    case NAME: {
      if (d) {
        const char* p = strchr(CHARSET, nameBuf[namePos]);
        int i = p ? p - CHARSET : 0;
        const int n = sizeof(CHARSET) - 1;
        i = ((i + d) % n + n) % n;
        nameBuf[namePos] = CHARSET[i];
      }
      if (b == nav::BTN_SHORT && ++namePos >= NAME_LEN) {
        int len = NAME_LEN;
        while (len > 0 && nameBuf[len - 1] == ' ') len--;
        if (len == 0) {
          toast("Nombre vacío");
        } else {
          Profile& p = storage::active();
          memset(p.name, 0, sizeof(p.name));
          memcpy(p.name, nameBuf, len);
          storage::saveActive();
          toast("Guardado");
        }
        scr = MENU;
      } else if (b == nav::BTN_LONG) {
        scr = MENU;
      }
      break;
    }

    case SCAN:
      if (d && rclink::scanCount()) listCursor = constrain(listCursor + d, 0, rclink::scanCount() - 1);
      if (b == nav::BTN_SHORT && rclink::scanCount() && rclink::bindState() != rclink::BIND_WAIT) {
        rclink::bind(rclink::scanItem(listCursor).mac);
      } else if (b == nav::BTN_LONG) {
        rclink::stopScan();
        rclink::clearBindState();
        scr = MENU;
      }
      break;

    case CALIB:
      if (b == nav::BTN_SHORT) {
        if (calStage == 0) {
          calStage = 1;
        } else {
          SysConfig& s = storage::sys;
          const int16_t tc = joyc->reg(IDX_THROTTLE), sc = joyc->reg(IDX_STEER);
          const bool okT = tc - calThr[0] >= 30 && calThr[1] - tc >= 30;
          const bool okS = sc - calStr[0] >= 30 && calStr[1] - sc >= 30;
          if (okT && okS && joyc->ok()) {
            s.thr_min = calThr[0]; s.thr_center = tc; s.thr_max = calThr[1];
            s.str_min = calStr[0]; s.str_center = sc; s.str_max = calStr[1];
            storage::saveSys();
            toast("Calibrado");
          } else {
            toast("Recorrido insuficiente");
          }
          scr = MENU;
        }
      } else if (b == nav::BTN_LONG) {
        scr = MENU;
      }
      break;

    case MONITOR:
    case STATS:
      if (b != nav::BTN_NONE) scr = MENU;
      break;

    case CONFIRM:
      if (d) confirmYes = d > 0;
      if (b == nav::BTN_SHORT) {
        scr = MENU;
        if (confirmYes && confirmFn) confirmFn();
      } else if (b == nav::BTN_LONG) {
        scr = MENU;
      }
      break;
  }
}

// ------------------------------------------------------------- dibujado ---
static void header(const char* left, const char* right) {
  oled.setFont(FONT);
  oled.drawUTF8(0, 11, left);
  if (right) oled.drawUTF8(128 - oled.getUTF8Width(right), 11, right);
}

static void row(int r, const char* txt, bool inverted = false) {
  const int y = 16 + r * 12;
  if (inverted) {
    oled.drawBox(0, y, 128, 12);
    oled.setDrawColor(0);
  }
  oled.drawUTF8(2, y + 10, txt);
  oled.setDrawColor(1);
}

static void rowLR(int r, const char* l, const char* rt, bool inverted) {
  row(r, l, inverted);
  if (inverted) oled.setDrawColor(0);
  oled.drawUTF8(126 - oled.getUTF8Width(rt), 26 + r * 12, rt);
  oled.setDrawColor(1);
}

static void drawHome(uint32_t now) {
  const Profile& p = storage::active();
  header(p.name, control::stateName());
  char buf[28];

  if (battery::txPresent()) {
    snprintf(buf, sizeof(buf), "TX %.2fV %3u%%%s", battery::txMv() / 1000.0f, battery::txPercent(),
             battery::txMv() < VBAT_LOW_MV ? " BAJA" : "");
  } else {
    snprintf(buf, sizeof(buf), "TX sin medida");
  }
  row(0, buf);

  const rc::Telemetry& t = rclink::telemetry();
  if (rclink::telemetryFresh(now) && (t.flags & rc::TLM_VBAT_VALID)) {
    snprintf(buf, sizeof(buf), "RX %.2fV %3u%%", t.vbat_mv / 1000.0f,
             battery::percentFor(t.vbat_mv, p.rx_cells, p.rx_chem));
  } else {
    snprintf(buf, sizeof(buf), "RX --");
  }
  row(1, buf);

  if (!rclink::bound()) snprintf(buf, sizeof(buf), "SIN VINCULAR");
  else if (control::linkLost(now)) snprintf(buf, sizeof(buf), "ENLACE PERDIDO");
  else if (!rclink::linked(now)) snprintf(buf, sizeof(buf), "SIN ENLACE");
  else if (rclink::rssi(now)) snprintf(buf, sizeof(buf), "%ddBm  %uHz", rclink::rssi(now), rclink::ctrlHz());
  else snprintf(buf, sizeof(buf), "ENLACE  %uHz", rclink::ctrlHz());
  row(2, buf);

  const uint8_t hold = control::armHoldPercent(now);
  if (hold) {
    row(3, "ARMAR");
    oled.drawFrame(40, 53, 86, 9);
    oled.drawBox(42, 55, 82 * hold / 100, 5);
  } else if (!control::inputValid()) {
    row(3, "ERROR JOYC");
  } else {
    snprintf(buf, sizeof(buf), "ESC %4u DIR %4u", control::escUs(), control::servoUs());
    row(3, buf);
  }
}

static void drawMenu() {
  const Level& L = stack[depth];
  const Menu& m = MENUS[L.menu];
  header(m.title, nullptr);
  char val[16];
  for (int r = 0; r < 4 && L.top + r < m.n; r++) {
    const Item& it = m.items[L.top + r];
    const bool sel = L.top + r == L.cursor;
    if (it.kind == K_SUB) rowLR(r, it.label, ">", sel);
    else if (it.kind == K_ACT) row(r, it.label, sel);
    else {
      formatValue(it, *valuePtr(it), val, sizeof(val));
      rowLR(r, it.label, val, sel);
    }
  }
}

static void drawEdit() {
  const Item& it = *editItem;
  header(it.label, nullptr);
  char buf[24];
  formatValue(it, *valuePtr(it), buf, sizeof(buf));
  oled.setFont(BIG);
  oled.drawUTF8((128 - oled.getUTF8Width(buf)) / 2, 40, buf);
  oled.setFont(FONT);
  if (it.tgt == T_SYS && it.off == offsetof(SysConfig, vbat_cal)) {
    snprintf(buf, sizeof(buf), "TX %.3f V", battery::txMv() / 1000.0f);
  } else {
    snprintf(buf, sizeof(buf), "ESC %4u DIR %4u", control::escUs(), control::servoUs());
  }
  row(3, buf);
}

static void drawProfiles() {
  header("PERFIL", nullptr);
  char buf[24];
  for (int i = 0; i < NUM_PROFILES; i++) {
    const Profile& p = storage::profiles[i];
    snprintf(buf, sizeof(buf), "%c %s", i == storage::sys.active_profile ? '*' : ' ', p.name);
    rowLR(i, buf, p.bound ? "RX" : "", i == listCursor);
  }
}

static void drawName() {
  header("NOMBRE", nullptr);
  oled.setFont(BIG);
  oled.drawStr(14, 40, nameBuf);
  oled.drawHLine(14 + namePos * 10, 43, 10);
  oled.setFont(FONT);
  row(3, "Pulsa=sig. Mant=sale");
}

static void drawScan() {
  header("BUSCAR RX", rclink::bindState() == rclink::BIND_WAIT ? "..." : nullptr);
  const int n = rclink::scanCount();
  if (!n) {
    row(0, "Buscando...");
    row(1, "Enciende el coche:");
    row(2, "empareja en 3 s");
    return;
  }
  const int top = max(0, listCursor - 3);
  char rs[8];
  for (int r = 0; r < 4 && top + r < n; r++) {
    const rclink::Found& f = rclink::scanItem(top + r);
    snprintf(rs, sizeof(rs), "%d", f.rssi);
    rowLR(r, f.name, f.rssi ? rs : "", top + r == listCursor);
  }
}

static void drawCalib() {
  header("CALIBRAR", joyc->ok() ? nullptr : "ERR");
  char buf[24];
  const int t = joyc->reg(IDX_THROTTLE), s = joyc->reg(IDX_STEER);
  if (calStage == 0) {
    row(0, "Mueve las palancas");
    row(1, "a todos los extremos");
    snprintf(buf, sizeof(buf), "A %3d [%3d-%3d]", t, calThr[0], calThr[1]);
    row(2, buf);
    snprintf(buf, sizeof(buf), "D %3d [%3d-%3d]", s, calStr[0], calStr[1]);
    row(3, buf);
  } else {
    row(0, "Suelta las palancas");
    row(1, "y pulsa la derecha");
    snprintf(buf, sizeof(buf), "A %3d  D %3d", t, s);
    row(3, buf);
  }
}

static void drawMonitor() {
  header("MONITOR I2C", joyc->ok() ? "OK" : "ERR");
  char buf[28];
  snprintf(buf, sizeof(buf), "60:%3u  61:%3u", joyc->reg(0), joyc->reg(1));
  row(0, buf);
  snprintf(buf, sizeof(buf), "62:%3u  63:%3u", joyc->reg(2), joyc->reg(3));
  row(1, buf);
  const uint8_t b = joyc->buttons();
  snprintf(buf, sizeof(buf), "64:0x%02X b0:%u b4:%u", b, b & 1, (b >> 4) & 1);
  row(2, buf);
  snprintf(buf, sizeof(buf), "A%+.2f D%+.2f E%lu", control::throttle(), control::steer(),
           (unsigned long)joyc->totalErrors());
  row(3, buf);
}

static void drawStats(uint32_t now) {
  header("ENLACE", rclink::linked(now) ? "OK" : "--");
  char buf[28];
  const uint8_t* m = storage::active().peer;
  if (rclink::bound()) snprintf(buf, sizeof(buf), "%02X:%02X:%02X:%02X:%02X:%02X", m[0], m[1], m[2], m[3], m[4], m[5]);
  else snprintf(buf, sizeof(buf), "Sin vincular");
  row(0, buf);
  snprintf(buf, sizeof(buf), "TX %uHz  RX %uHz", rclink::ctrlHz(), rclink::telemHz());
  row(1, buf);
  snprintf(buf, sizeof(buf), "RSSI %d  Perd. %u", rclink::rssi(now),
           rclink::telemetryFresh(now) ? rclink::telemetry().lost : 0);
  row(2, buf);
  snprintf(buf, sizeof(buf), "Ses %08lX E%lu", (unsigned long)rclink::session(),
           (unsigned long)radio::sendErrors());
  row(3, buf);
}

static void drawConfirm() {
  header(confirmTitle, nullptr);
  row(1, "¿Seguro?");
  oled.setDrawColor(1);
  if (!confirmYes) oled.drawBox(10, 52, 40, 12);
  else oled.drawBox(78, 52, 40, 12);
  oled.setDrawColor(confirmYes ? 1 : 0);
  oled.drawUTF8(24, 62, "No");
  oled.setDrawColor(confirmYes ? 0 : 1);
  oled.drawUTF8(92, 62, "Sí");
  oled.setDrawColor(1);
}

static void drawToast() {
  oled.setFont(FONT);
  oled.setDrawColor(0);
  oled.drawBox(4, 28, 120, 22);
  oled.setDrawColor(1);
  oled.drawFrame(4, 28, 120, 22);
  oled.drawUTF8((128 - oled.getUTF8Width(toastMsg)) / 2, 43, toastMsg);
}

static void render(uint32_t now) {
  if (contrastApplied != storage::sys.oled_contrast) {
    contrastApplied = storage::sys.oled_contrast;
    oled.setContrast(contrastApplied * 255 / 100);
  }
  oled.clearBuffer();
  oled.setFont(FONT);
  oled.setDrawColor(1);
  switch (scr) {
    case HOME: drawHome(now); break;
    case MENU: drawMenu(); break;
    case EDIT: drawEdit(); break;
    case PROFILES: drawProfiles(); break;
    case NAME: drawName(); break;
    case SCAN: drawScan(); break;
    case CALIB: drawCalib(); break;
    case MONITOR: drawMonitor(); break;
    case STATS: drawStats(now); break;
    case CONFIRM: drawConfirm(); break;
  }
  if ((int32_t)(toastUntil - now) > 0) drawToast();
}

// ---------------------------------------------------------------- público ---
void begin(JoyC* joy) {
  joyc = joy;
  oled.setI2CAddress(OLED_ADDR * 2);
  oled.setBusClock(I2C_HZ);
  oled.begin();
  oled.clearBuffer();
  oled.setFont(FONT);
  oled.drawUTF8(0, 11, "RC JoyC V4");
  oled.drawUTF8(0, 30, "Emisor " FW_VERSION);
  oled.drawUTF8(0, 44, "Arranque desarmado");
  oled.sendBuffer();
  lastInput = millis();
}

void update(uint32_t now) {
  nav::setValueMode(scr == EDIT || scr == NAME || scr == CONFIRM);
  const int32_t d = nav::takeDetents();
  const nav::Button b = nav::takeButton();
  if (d || b != nav::BTN_NONE) {
    lastInput = now;
    if (asleep) {  // el primer gesto solo despierta
      asleep = false;
      oled.setPowerSave(0);
      return;
    }
    handleInput(d, b);
  }

  // Seguimiento continuo del asistente de calibración.
  if (scr == CALIB && calStage == 0 && joyc->ok()) {
    const int16_t t = joyc->reg(IDX_THROTTLE), s = joyc->reg(IDX_STEER);
    calThr[0] = min(calThr[0], t); calThr[1] = max(calThr[1], t);
    calStr[0] = min(calStr[0], s); calStr[1] = max(calStr[1], s);
  }

  // Resultado de la vinculación.
  if (scr == SCAN && rclink::bindState() == rclink::BIND_OK) {
    rclink::stopScan();
    rclink::clearBindState();
    toast("Vinculado");
    scr = MENU;
  } else if (scr == SCAN && rclink::bindState() == rclink::BIND_FAIL) {
    rclink::clearBindState();
    toast("Sin respuesta");
  }

  // Apagado de pantalla solo desarmado y en reposo.
  const uint32_t timeout = (uint32_t)storage::sys.screen_timeout * 1000;
  const bool idle = control::state() == control::DISARMED && !control::linkLost(now);
  if (!asleep && timeout && idle && now - lastInput > timeout) {
    asleep = true;
    oled.setPowerSave(1);
  } else if (asleep && !idle) {
    asleep = false;
    oled.setPowerSave(0);
  }

  if (!asleep && pushIdx >= 8 && now - lastFrame >= UI_FRAME_MS) {
    lastFrame = now;
    render(now);
    pushIdx = 0;
  }
}

void pushRow() {
  if (pushIdx < 8) oled.updateDisplayArea(0, pushIdx++, 16, 1);
}

}  // namespace ui
