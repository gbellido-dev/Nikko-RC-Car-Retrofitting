// Protocolo de enlace del emisor: sesión, control, telemetría, búsqueda y vinculación.
#pragma once
#include <stdint.h>

#include "rc_protocol.h"

namespace rclink {
struct Found {
  uint8_t mac[6];
  char name[12];
  int8_t rssi;
};
enum BindState : uint8_t { BIND_IDLE, BIND_WAIT, BIND_OK, BIND_FAIL };

bool begin();
void poll(uint32_t now);
void sendControl(uint16_t esc_us, uint16_t servo_us, uint16_t fs_esc, uint16_t fs_servo,
                 bool wantArmed);
void onProfileChanged();

bool bound();
bool linked(uint32_t now);         // telemetría reciente del receptor vinculado
bool everLinked();                 // hubo enlace en esta sesión
bool telemetryFresh(uint32_t now);
const rc::Telemetry& telemetry();
bool rxArmed(uint32_t now);
int8_t rssi(uint32_t now);         // 0 = desconocido
uint16_t ctrlHz();
uint16_t telemHz();
uint32_t session();

void startScan();
void stopScan();
bool scanning();
int scanCount();
const Found& scanItem(int i);

void bind(const uint8_t* mac);
BindState bindState();
void clearBindState();
void unbind();
}  // namespace rclink
