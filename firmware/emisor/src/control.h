// Entradas, mezcla a pulsos, máquina de estados de seguridad e indicador RGB.
#pragma once
#include <stdint.h>

#include "joyc.h"

namespace control {
enum State : uint8_t { DISARMED, ARM_PENDING, ARMED, FAILSAFE };

void begin(JoyC* joy);
void tick(uint32_t now);  // 100 Hz: leer JoyC, estados, enviar
State state();
const char* stateName();
uint16_t escUs();
uint16_t servoUs();
float throttle();     // -1..1 tras calibración y zona muerta
float steer();
bool inputValid();
uint8_t buttons();     // registro de pulsadores del último ciclo (0 si JoyC inválido)
uint8_t armHoldPercent(uint32_t now);  // progreso de la pulsación de armado
bool linkLost(uint32_t now);           // hubo enlace y se ha perdido
}  // namespace control
