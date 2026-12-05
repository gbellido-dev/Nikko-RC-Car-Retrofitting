#include "battery.h"

#include <Arduino.h>

#include "config.h"

namespace battery {

struct Pt { uint16_t mv; uint8_t pct; };
// Curvas aproximadas en reposo; no miden capacidad (README §7).
static const Pt LI[] = {{3300, 0}, {3500, 5}, {3600, 10}, {3700, 25}, {3800, 45},
                        {3900, 65}, {4000, 80}, {4100, 90}, {4200, 100}};
static const Pt NIMH[] = {{1000, 0}, {1100, 5}, {1150, 10}, {1200, 25},
                          {1250, 50}, {1300, 75}, {1350, 90}, {1400, 100}};

static uint8_t interp(const Pt* t, int n, uint16_t mv) {
  if (mv <= t[0].mv) return t[0].pct;
  for (int i = 1; i < n; i++) {
    if (mv <= t[i].mv) {
      return t[i - 1].pct + (uint32_t)(mv - t[i - 1].mv) * (t[i].pct - t[i - 1].pct) /
                                (t[i].mv - t[i - 1].mv);
    }
  }
  return 100;
}

uint8_t percentFor(uint16_t packMv, int16_t cells, int16_t chem) {
  if (cells < 1) cells = 1;
  uint16_t cell = packMv / cells;
  if (chem == CHEM_NIMH) return interp(NIMH, sizeof(NIMH) / sizeof(Pt), cell);
  return interp(LI, sizeof(LI) / sizeof(Pt), cell);
}

static float filt = 0;
static bool init = false;

void begin() {
  analogReadResolution(12);
  analogSetPinAttenuation(PIN_VBAT, ADC_11db);
}

void update() {
  float mv = analogReadMilliVolts(PIN_VBAT) * VBAT_DIVIDER * storage::sys.vbat_cal / 1000.0f;
  if (!init) {
    filt = mv;
    init = true;
  } else {
    filt += 0.1f * (mv - filt);
  }
}

uint16_t txMv() { return (uint16_t)filt; }
bool txPresent() { return filt >= VBAT_PRESENT_MIN_MV; }
uint8_t txPercent() { return percentFor(txMv(), 1, CHEM_LIPO); }

}  // namespace battery
