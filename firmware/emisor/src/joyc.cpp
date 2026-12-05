#include "joyc.h"

#include <Wire.h>
#include <string.h>

bool JoyC::read8(uint8_t reg, uint8_t& v) {
  Wire.beginTransmission(JOYC_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission() != 0) return false;
  if (Wire.requestFrom(JOYC_ADDR, uint8_t(1)) != 1) return false;
  v = Wire.read();
  return true;
}

bool JoyC::write8(uint8_t reg, uint8_t v) {
  Wire.beginTransmission(JOYC_ADDR);
  Wire.write(reg);
  Wire.write(v);
  return Wire.endTransmission() == 0;
}

void JoyC::poll() {
  uint8_t tmp[NUM_REGS];
  bool good = true;
  // Registro a registro: no se asume autoincremento (README §6).
  for (uint8_t i = 0; i < NUM_REGS && good; i++) good = read8(REG_FIRST + i, tmp[i]);
  for (uint8_t i = 0; i < IDX_BTN && good; i++) good = tmp[i] <= JOYC_AXIS_MAX;
  if (good) {
    memcpy(regs_, tmp, sizeof(regs_));
    errs_ = 0;
    seen_ = true;
  } else {
    total_++;
    if (errs_ < 255) errs_++;
  }
}

void JoyC::setRgb(uint8_t r, uint8_t g, uint8_t b) {
  const uint8_t v[3] = {r, g, b};
  for (int i = 0; i < 3; i++) {
    if (rgb_[i] == v[i]) continue;
    rgb_[i] = write8(REG_RGB_R + i, v[i]) ? v[i] : -1;  // -1: reintentar
  }
}
