// Protocolo ESP-NOW compartido entre emisor (mando) y receptor (coche).
// Cualquier cambio de estructura obliga a subir rc::VERSION en ambos extremos.
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>

namespace rc {

constexpr uint16_t MAGIC = 0x5243;        // 'RC'
constexpr uint8_t VERSION = 1;
constexpr uint8_t WIFI_CHANNEL = 1;       // Debe coincidir en emisor y receptor

constexpr uint16_t PULSE_MIN = 1000;      // us
constexpr uint16_t PULSE_MAX = 2000;      // us
constexpr uint16_t PULSE_NEUTRAL = 1500;  // us

// Timeout que el RECEPTOR debe aplicar por su cuenta (README §8).
constexpr uint16_t RX_FAILSAFE_TIMEOUT_MS = 200;
// Ventana de emparejamiento del RECEPTOR tras cada arranque.
constexpr uint16_t RX_PAIRING_WINDOW_MS = 3000;
// Mandos que puede recordar un receptor; obedece a uno solo a la vez.
constexpr uint8_t RX_MAX_TRANSMITTERS = 4;
// Desarmado y sin CONTROL del propietario este tiempo => otro mando puede tomarlo.
constexpr uint16_t RX_OWNER_RELEASE_MS = 1000;

enum MsgType : uint8_t {
  DISCOVER = 1,   // TX -> broadcast: ¿hay receptores en modo emparejamiento?
  ANNOUNCE = 2,   // RX -> TX: respuesta a DISCOVER con nombre
  BIND_REQ = 3,   // TX -> RX: solicitud de vinculación
  BIND_ACK = 4,   // RX -> TX: vinculación aceptada
  CONTROL = 5,    // TX -> RX: 100 Hz, pulsos y orden de armado
  TELEMETRY = 6,  // RX -> TX: estado real de armado, batería, enlace
  UNBIND = 7,     // TX -> RX: olvidar a este mando
};

struct __attribute__((packed)) Header {
  uint16_t magic;
  uint8_t version;
  uint8_t type;
  uint32_t session;  // Aleatorio por arranque del emisor; el RX lo devuelve
  uint16_t seq;
};

// Paquete sin carga (DISCOVER, BIND_REQ, BIND_ACK, UNBIND)
struct __attribute__((packed)) Simple {
  Header h;
  uint16_t crc;
};

enum ControlFlags : uint8_t {
  CTRL_WANT_ARMED = 0x01,  // El RX solo arma en el flanco 0->1 y con ESC en neutro
};

struct __attribute__((packed)) Control {
  Header h;
  uint16_t esc_us;       // Pulso ESC deseado (el RX lo ignora si no está armado)
  uint16_t servo_us;     // Pulso servo (el RX puede seguirlo aun desarmado)
  uint16_t fs_esc_us;    // Posición segura ESC para failsafe/desarmado
  uint16_t fs_servo_us;  // Posición segura servo
  uint8_t flags;
  uint16_t crc;
};

enum TelemetryFlags : uint8_t {
  TLM_ARMED = 0x01,       // ACK de aplicación: el RX está realmente armado
  TLM_FAILSAFE = 0x02,    // El RX entró en failsafe desde el último armado
  TLM_VBAT_VALID = 0x04,
  TLM_RSSI_VALID = 0x08,
};

struct __attribute__((packed)) Telemetry {
  Header h;               // h.session = sesión del emisor que se atiende
  uint8_t flags;
  uint16_t vbat_mv;       // Batería del coche
  int8_t rssi;            // RSSI con que el RX recibe al TX (dBm)
  uint16_t last_ctrl_seq;
  uint16_t lost;          // Paquetes CONTROL perdidos (contador del RX)
  uint16_t crc;
};

struct __attribute__((packed)) Announce {
  Header h;
  char name[12];
  uint16_t crc;
};

inline uint16_t crc16(const uint8_t* d, size_t n) {
  uint16_t c = 0xFFFF;  // CRC-16/CCITT-FALSE
  while (n--) {
    c ^= uint16_t(*d++) << 8;
    for (int i = 0; i < 8; i++) c = (c & 0x8000) ? (c << 1) ^ 0x1021 : (c << 1);
  }
  return c;
}

template <typename T>
inline void seal(T& p) {
  p.crc = crc16(reinterpret_cast<const uint8_t*>(&p), sizeof(T) - sizeof(uint16_t));
}

// Valida longitud, cabecera, tipo y CRC; copia a out.
template <typename T>
inline bool parse(const uint8_t* d, size_t len, uint8_t type, T& out) {
  if (len != sizeof(T)) return false;
  memcpy(&out, d, sizeof(T));
  if (out.h.magic != MAGIC || out.h.version != VERSION || out.h.type != type) return false;
  return out.crc == crc16(d, sizeof(T) - sizeof(uint16_t));
}

}  // namespace rc
