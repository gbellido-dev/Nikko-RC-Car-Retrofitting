// OLED 128x64 (amarillo filas 0-15, azul 16-63) y menús con encoder.
// El framebuffer se envía por filas de 8 px intercaladas con el ciclo de 100 Hz
// para que el refresco de pantalla no retrase el envío de control.
#pragma once
#include <stdint.h>

class JoyC;

namespace ui {
void begin(JoyC* joy);
void update(uint32_t now);  // entrada + renderizado en RAM (sin I2C largo)
void pushRow();             // envía una franja de 8 px (~3 ms a 400 kHz)
void toast(const char* msg);
bool onHome();
}  // namespace ui
