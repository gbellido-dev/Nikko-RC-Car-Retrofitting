// Batería del mando (ADC) y estimación orientativa de carga.
#pragma once
#include <stdint.h>

#include "storage.h"

namespace battery {
void begin();
void update();  // llamar cada ~50 ms
uint16_t txMv();
bool txPresent();  // false si el divisor no está montado
uint8_t txPercent();
// Porcentaje orientativo según tensión por celda y química.
uint8_t percentFor(uint16_t packMv, int16_t cells, int16_t chem);
}  // namespace battery
