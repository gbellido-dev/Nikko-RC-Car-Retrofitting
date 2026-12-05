#include "rclink.h"

#include <Arduino.h>
#include <esp_system.h>
#if __has_include(<esp_random.h>)
#include <esp_random.h>
#endif

#include "config.h"
#include "radio.h"
#include "storage.h"

namespace rclink {

static uint32_t sess = 0;
static uint16_t seq = 0;
static rc::Telemetry tlm = {};
static uint32_t tlmMs = 0;
static bool haveTlm = false, wasLinked = false;
static int8_t localRssi = 0;

static bool scanOn = false;
static uint32_t lastDiscover = 0;
static Found found[6];
static int nFound = 0;

static BindState bstate = BIND_IDLE;
static uint8_t bindMac[6];
static uint32_t bindStart = 0, bindLastTx = 0;

static uint32_t ctrlCount = 0, tlmCount = 0, statMs = 0;
static uint16_t ctrlRate = 0, tlmRate = 0;

static void header(rc::Header& h, uint8_t type) {
  h.magic = rc::MAGIC;
  h.version = rc::VERSION;
  h.type = type;
  h.session = sess;
  h.seq = seq++;
}

static void sendSimple(const uint8_t* mac, uint8_t type) {
  rc::Simple s = {};
  header(s.h, type);
  rc::seal(s);
  radio::send(mac, &s, sizeof(s));
}

static void resetLinkState() {
  haveTlm = false;
  wasLinked = false;
  tlmMs = 0;
}

bool begin() {
  sess = esp_random();
  bool ok = radio::begin(rc::WIFI_CHANNEL);
  if (bound()) radio::ensurePeer(storage::active().peer);
  return ok;
}

bool bound() { return storage::active().bound != 0; }

void onProfileChanged() {
  resetLinkState();
  if (bound()) radio::ensurePeer(storage::active().peer);
}

static void handle(const radio::Packet& p, uint32_t now) {
  if (p.len < sizeof(rc::Header)) return;
  const uint8_t type = p.data[3];
  Profile& prof = storage::active();
  switch (type) {
    case rc::TELEMETRY: {
      rc::Telemetry t;
      if (!rc::parse(p.data, p.len, rc::TELEMETRY, t)) return;
      if (!bound() || memcmp(p.mac, prof.peer, 6) != 0 || t.h.session != sess) return;
      tlm = t;
      tlmMs = now;
      haveTlm = true;
      wasLinked = true;
      if (p.rssi) localRssi = p.rssi;
      tlmCount++;
      break;
    }
    case rc::ANNOUNCE: {
      rc::Announce a;
      if (!scanOn || !rc::parse(p.data, p.len, rc::ANNOUNCE, a)) return;
      int i = 0;
      while (i < nFound && memcmp(found[i].mac, p.mac, 6) != 0) i++;
      if (i == nFound) {
        if (nFound == 6) return;
        nFound++;
      }
      memcpy(found[i].mac, p.mac, 6);
      memcpy(found[i].name, a.name, sizeof(a.name));
      found[i].name[sizeof(found[i].name) - 1] = 0;
      found[i].rssi = p.rssi;
      break;
    }
    case rc::BIND_ACK: {
      rc::Simple s;
      if (bstate != BIND_WAIT || !rc::parse(p.data, p.len, rc::BIND_ACK, s)) return;
      if (memcmp(p.mac, bindMac, 6) != 0 || s.h.session != sess) return;
      memcpy(prof.peer, bindMac, 6);
      prof.bound = 1;
      storage::saveActive();
      resetLinkState();
      bstate = BIND_OK;
      break;
    }
    default:
      break;
  }
}

void poll(uint32_t now) {
  radio::Packet p;
  while (radio::receive(p)) handle(p, now);

  if (scanOn && now - lastDiscover >= 300) {
    lastDiscover = now;
    sendSimple(radio::BROADCAST, rc::DISCOVER);
  }
  if (bstate == BIND_WAIT) {
    if (now - bindStart > 2000) {
      bstate = BIND_FAIL;
    } else if (now - bindLastTx >= 250) {
      bindLastTx = now;
      sendSimple(bindMac, rc::BIND_REQ);
    }
  }
  if (now - statMs >= 1000) {
    statMs = now;
    ctrlRate = ctrlCount;
    tlmRate = tlmCount;
    ctrlCount = tlmCount = 0;
  }
}

void sendControl(uint16_t esc_us, uint16_t servo_us, uint16_t fs_esc, uint16_t fs_servo,
                 bool wantArmed) {
  if (!bound()) return;
  rc::Control c = {};
  header(c.h, rc::CONTROL);
  c.esc_us = esc_us;
  c.servo_us = servo_us;
  c.fs_esc_us = fs_esc;
  c.fs_servo_us = fs_servo;
  c.flags = wantArmed ? rc::CTRL_WANT_ARMED : 0;
  rc::seal(c);
  if (radio::send(storage::active().peer, &c, sizeof(c))) ctrlCount++;
}

bool linked(uint32_t now) { return bound() && haveTlm && now - tlmMs < LINK_TIMEOUT_MS; }
bool everLinked() { return wasLinked; }
bool telemetryFresh(uint32_t now) { return haveTlm && now - tlmMs < TELEM_STALE_MS; }
const rc::Telemetry& telemetry() { return tlm; }
bool rxArmed(uint32_t now) { return linked(now) && (tlm.flags & rc::TLM_ARMED); }
int8_t rssi(uint32_t now) {
  if (!telemetryFresh(now)) return 0;
  return (tlm.flags & rc::TLM_RSSI_VALID) ? tlm.rssi : localRssi;
}
uint16_t ctrlHz() { return ctrlRate; }
uint16_t telemHz() { return tlmRate; }
uint32_t session() { return sess; }

void startScan() {
  nFound = 0;
  scanOn = true;
  lastDiscover = 0;
}
void stopScan() { scanOn = false; }
bool scanning() { return scanOn; }
int scanCount() { return nFound; }
const Found& scanItem(int i) { return found[i]; }

void bind(const uint8_t* mac) {
  memcpy(bindMac, mac, 6);
  radio::ensurePeer(mac);
  bstate = BIND_WAIT;
  bindStart = millis();
  bindLastTx = 0;
}
BindState bindState() { return bstate; }
void clearBindState() { bstate = BIND_IDLE; }

void unbind() {
  Profile& p = storage::active();
  if (p.bound) {
    for (int i = 0; i < 3; i++) sendSimple(p.peer, rc::UNBIND);
    radio::removePeer(p.peer);
  }
  p.bound = 0;
  memset(p.peer, 0, 6);
  storage::saveActive();
  resetLinkState();
}

}  // namespace rclink
