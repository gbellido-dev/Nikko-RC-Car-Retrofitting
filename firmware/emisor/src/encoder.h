// Encoder HW-040: giro por interrupción, pulsador por sondeo con antirrebote.
#pragma once
#include <stdint.h>

namespace enc {
enum Button : uint8_t { BTN_NONE, BTN_SHORT, BTN_LONG };
void begin();
void poll(uint32_t now);
int32_t takeDetents();  // pasos desde la última llamada (+ horario)
Button takeButton();
}  // namespace enc
