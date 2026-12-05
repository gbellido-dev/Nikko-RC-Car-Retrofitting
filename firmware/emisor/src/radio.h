// Capa ESP-NOW mínima: cola de recepción con RSSI y envío.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace radio {
struct Packet {
  uint8_t mac[6];
  uint8_t len;
  int8_t rssi;  // 0 si no disponible
  uint8_t data[48];
};
extern const uint8_t BROADCAST[6];

bool begin(uint8_t channel);
bool receive(Packet& out);  // no bloqueante
bool send(const uint8_t* mac, const void* data, size_t len);
bool ensurePeer(const uint8_t* mac);
void removePeer(const uint8_t* mac);
uint32_t sendErrors();
}  // namespace radio
