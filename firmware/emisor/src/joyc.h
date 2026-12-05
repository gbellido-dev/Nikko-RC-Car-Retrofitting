// Lectura I2C del M5Stack JoyC (STM32F030, 0x38).
#pragma once
#include <stdint.h>

#include "config.h"

class JoyC {
 public:
  void poll();  // lee 0x60..0x64; llamar a 100 Hz
  bool ok() const { return seen_ && errs_ < JOYC_MAX_ERRORS; }
  uint8_t reg(uint8_t idx) const { return regs_[idx]; }
  uint8_t buttons() const { return regs_[IDX_BTN]; }
  uint32_t totalErrors() const { return total_; }
  void setRgb(uint8_t r, uint8_t g, uint8_t b);  // solo escribe si cambia

 private:
  bool read8(uint8_t reg, uint8_t& v);
  bool write8(uint8_t reg, uint8_t v);
  uint8_t regs_[NUM_REGS] = {100, 100, 100, 100, 0};
  uint8_t errs_ = 0;
  bool seen_ = false;
  uint32_t total_ = 0;
  int16_t rgb_[3] = {-1, -1, -1};
};
