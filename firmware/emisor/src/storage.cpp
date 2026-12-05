#include "storage.h"

#include <Arduino.h>
#include <Preferences.h>

#include "rc_protocol.h"

namespace storage {

static constexpr uint16_t SCHEMA = 1;
static Preferences prefs;
SysConfig sys;
Profile profiles[NUM_PROFILES];

static void defaultsSys(SysConfig& s) {
  memset(&s, 0, sizeof(s));
  s.schema = SCHEMA;
  s.active_profile = 0;
  s.oled_contrast = 60;
  s.rgb_brightness = 30;
  s.screen_timeout = 60;
  s.vbat_cal = 1000;
  s.thr_min = 0; s.thr_center = 100; s.thr_max = 200;
  s.str_min = 0; s.str_center = 100; s.str_max = 200;
  s.str_deadband = 3;
}

static void defaultsProfile(Profile& p, int i) {
  memset(&p, 0, sizeof(p));
  p.schema = SCHEMA;
  snprintf(p.name, sizeof(p.name), "COCHE %d", i + 1);
  p.servo_center = rc::PULSE_NEUTRAL;
  p.servo_left = 400;
  p.servo_right = 400;
  p.esc_neutral = rc::PULSE_NEUTRAL;
  p.esc_fwd = 100;
  p.esc_rev = 50;
  p.esc_deadband = 3;
  p.rx_chem = CHEM_NIMH;  // prototipo: 6 x NiMH 1,2 V
  p.rx_cells = 6;
}

static void key(char* buf, int i) { snprintf(buf, 4, "p%d", i); }

void begin() {
  prefs.begin("rc_tx", false);
  if (prefs.getBytes("sys", &sys, sizeof(sys)) != sizeof(sys) || sys.schema != SCHEMA) {
    defaultsSys(sys);
    saveSys();
  }
  for (int i = 0; i < NUM_PROFILES; i++) {
    char k[4];
    key(k, i);
    Profile& p = profiles[i];
    if (prefs.getBytes(k, &p, sizeof(p)) != sizeof(p) || p.schema != SCHEMA) {
      defaultsProfile(p, i);
      saveProfile(i);
    }
    p.name[NAME_LEN] = 0;
  }
  if (sys.active_profile < 0 || sys.active_profile >= NUM_PROFILES) sys.active_profile = 0;
}

Profile& active() { return profiles[sys.active_profile]; }

void saveSys() { prefs.putBytes("sys", &sys, sizeof(sys)); }

void saveProfile(int i) {
  char k[4];
  key(k, i);
  prefs.putBytes(k, &profiles[i], sizeof(Profile));
}

void saveActive() { saveProfile(sys.active_profile); }

void resetProfile(int i) {
  defaultsProfile(profiles[i], i);
  saveProfile(i);
}

void factoryReset() {
  prefs.clear();
  defaultsSys(sys);
  saveSys();
  for (int i = 0; i < NUM_PROFILES; i++) resetProfile(i);
}

}  // namespace storage
