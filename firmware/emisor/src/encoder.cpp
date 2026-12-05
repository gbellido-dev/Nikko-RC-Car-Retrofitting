#include "encoder.h"

#include <Arduino.h>

#include "config.h"

namespace enc {

static volatile int32_t steps = 0;
static volatile uint8_t prev = 0;
static const int8_t TABLE[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};

static void IRAM_ATTR isr() {
  uint8_t s = (digitalRead(PIN_ENC_CLK) << 1) | digitalRead(PIN_ENC_DT);
  steps += TABLE[(prev << 2) | s];
  prev = s;
}

static bool lastRaw = true, stable = true, longFired = false;
static uint32_t changeMs = 0, pressMs = 0;
static Button pending = BTN_NONE;

void begin() {
  // El HW-040 lleva pull-ups de 10k en CLK/DT (alimentar a 3,3 V).
  pinMode(PIN_ENC_CLK, INPUT_PULLUP);
  pinMode(PIN_ENC_DT, INPUT_PULLUP);
  pinMode(PIN_ENC_SW, INPUT_PULLUP);  // SW no suele llevar pull-up
  prev = (digitalRead(PIN_ENC_CLK) << 1) | digitalRead(PIN_ENC_DT);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_CLK), isr, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_DT), isr, CHANGE);
}

void poll(uint32_t now) {
  bool raw = digitalRead(PIN_ENC_SW);
  if (raw != lastRaw) {
    lastRaw = raw;
    changeMs = now;
  }
  if (now - changeMs >= 20 && raw != stable) {
    stable = raw;
    if (!stable) {
      pressMs = now;
      longFired = false;
    } else if (!longFired) {
      pending = BTN_SHORT;
    }
  }
  if (!stable && !longFired && now - pressMs >= LONG_PRESS_MS) {
    longFired = true;
    pending = BTN_LONG;  // se dispara mientras se mantiene pulsado
  }
}

int32_t takeDetents() {
  noInterrupts();
  int32_t d = steps / ENC_STEPS_PER_DETENT;
  steps -= d * ENC_STEPS_PER_DETENT;
  interrupts();
  return ENC_REVERSE ? -d : d;
}

Button takeButton() {
  Button b = pending;
  pending = BTN_NONE;
  return b;
}

}  // namespace enc
