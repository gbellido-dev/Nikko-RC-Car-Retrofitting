#include "radio.h"

#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

namespace radio {

const uint8_t BROADCAST[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
static QueueHandle_t queue = nullptr;
static uint32_t errors = 0;

static void enqueue(const uint8_t* mac, const uint8_t* data, int len, int8_t rssi) {
  if (!queue || len <= 0 || len > (int)sizeof(Packet::data)) return;
  Packet p;
  memcpy(p.mac, mac, 6);
  p.len = (uint8_t)len;
  p.rssi = rssi;
  memcpy(p.data, data, len);
  xQueueSend(queue, &p, 0);  // si la cola está llena se descarta
}

#if ESP_ARDUINO_VERSION_MAJOR >= 3
static void onRecv(const esp_now_recv_info_t* info, const uint8_t* data, int len) {
  enqueue(info->src_addr, data, len, info->rx_ctrl ? (int8_t)info->rx_ctrl->rssi : 0);
}
#else
// Core 2.x no entrega RSSI: se captura de la trama de acción ESP-NOW en modo promiscuo.
static volatile int8_t sniffRssi = 0;
static uint8_t sniffMac[6];
static void onSniff(void* buf, wifi_promiscuous_pkt_type_t type) {
  if (type != WIFI_PKT_MGMT) return;
  const wifi_promiscuous_pkt_t* p = (const wifi_promiscuous_pkt_t*)buf;
  const uint8_t* f = p->payload;
  if (p->rx_ctrl.sig_len < 25 || f[0] != 0xD0 || f[24] != 0x7F) return;  // acción, vendor
  memcpy(sniffMac, f + 10, 6);
  sniffRssi = p->rx_ctrl.rssi;
}
static void onRecv(const uint8_t* mac, const uint8_t* data, int len) {
  int8_t rssi = memcmp(mac, sniffMac, 6) == 0 ? sniffRssi : 0;
  enqueue(mac, data, len, rssi);
}
#endif

bool begin(uint8_t channel) {
  queue = xQueueCreate(8, sizeof(Packet));
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  esp_wifi_set_ps(WIFI_PS_NONE);  // menor latencia
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_channel(channel, WIFI_SECOND_CHAN_NONE);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  esp_wifi_set_promiscuous(false);
#else
  wifi_promiscuous_filter_t filt = {.filter_mask = WIFI_PROMIS_FILTER_MASK_MGMT};
  esp_wifi_set_promiscuous_filter(&filt);
  esp_wifi_set_promiscuous_rx_cb(onSniff);
#endif
  if (esp_now_init() != ESP_OK) return false;
  esp_now_register_recv_cb(onRecv);
  return ensurePeer(BROADCAST);
}

bool ensurePeer(const uint8_t* mac) {
  if (esp_now_is_peer_exist(mac)) return true;
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, mac, 6);
  peer.channel = 0;  // canal actual
  peer.ifidx = WIFI_IF_STA;
  peer.encrypt = false;  // TODO: LMK por receptor (README §10)
  return esp_now_add_peer(&peer) == ESP_OK;
}

void removePeer(const uint8_t* mac) {
  if (esp_now_is_peer_exist(mac)) esp_now_del_peer(mac);
}

bool receive(Packet& out) { return queue && xQueueReceive(queue, &out, 0) == pdTRUE; }

bool send(const uint8_t* mac, const void* data, size_t len) {
  bool ok = esp_now_send(mac, (const uint8_t*)data, len) == ESP_OK;
  if (!ok) errors++;
  return ok;
}

uint32_t sendErrors() { return errors; }

}  // namespace radio
