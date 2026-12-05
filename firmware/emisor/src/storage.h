// Perfiles por vehículo y configuración del sistema en NVS.
#pragma once
#include <stdint.h>

constexpr int NUM_PROFILES = 4;
constexpr int NAME_LEN = 10;  // + terminador

enum Chem : int16_t { CHEM_NIMH = 0, CHEM_LIPO = 1 };

// Todos los campos editables son int16_t para que el menú sea genérico.
struct Profile {
  uint16_t schema;
  char name[NAME_LEN + 2];
  uint8_t peer[6];
  int16_t bound;
  // Dirección
  int16_t servo_center, servo_trim, servo_left, servo_right;
  int16_t servo_invert, servo_expo, servo_speed;
  // Motor
  int16_t esc_neutral, esc_fwd, esc_rev, esc_invert;
  int16_t esc_ramp_acc, esc_ramp_brk, esc_deadband;
  // Batería del coche
  int16_t rx_chem, rx_cells;
};

struct SysConfig {
  uint16_t schema;
  int16_t active_profile;
  int16_t oled_contrast;   // %
  int16_t rgb_brightness;  // %
  int16_t screen_timeout;  // s, 0 = nunca
  int16_t vbat_cal;        // factor x1000
  // Calibración JoyC (valores 0..200)
  int16_t thr_min, thr_center, thr_max;
  int16_t str_min, str_center, str_max;
  int16_t str_deadband;    // %
};

namespace storage {
extern SysConfig sys;
extern Profile profiles[NUM_PROFILES];

void begin();
Profile& active();
void saveSys();
void saveProfile(int i);
void saveActive();
void resetProfile(int i);
void factoryReset();
}  // namespace storage
