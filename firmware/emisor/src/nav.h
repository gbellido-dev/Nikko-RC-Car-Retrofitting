// Navegación de menús con las propias palancas (sustituye al encoder, V0.2).
// Solo genera eventos con el coche DESARMADO: armado, las palancas conducen.
//   - Palanca izquierda arriba/abajo o derecha izquierda/derecha: pasos.
//   - Pulsador derecho (apretar la palanca derecha): corto = OK, largo = atrás.
//   - El pulsador izquierdo sigue reservado para armar (mantener en inicio).
#pragma once
#include <stdint.h>

namespace nav {
enum Button : uint8_t { BTN_NONE, BTN_SHORT, BTN_LONG };
void poll(uint32_t now);         // llamar tras control::tick (100 Hz)
void setValueMode(bool value);   // true: editar valor (arriba = +); false: listas (abajo = +)
int32_t takeDetents();
Button takeButton();
}  // namespace nav
