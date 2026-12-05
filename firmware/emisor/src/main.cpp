// Emisor RC JoyC V4 — ESP32-C3 SuperMini.
// Bucle cooperativo: control a 100 Hz con prioridad; la pantalla se envía por
// franjas entre ciclos y nunca bloquea el envío. Arranca siempre desarmado.
#include <Arduino.h>
#include <Wire.h>

#include "battery.h"
#include "config.h"
#include "control.h"
#include "encoder.h"
#include "joyc.h"
#include "rclink.h"
#include "storage.h"
#include "ui.h"

static JoyC joyc;
static uint32_t nextCtrl = 0, nextBat = 0;

void setup() {
  Serial.begin(115200);
  storage::begin();
  Wire.begin(PIN_SDA, PIN_SCL, I2C_HZ);
  Wire.setTimeOut(5);  // un bus colgado no debe parar el bucle
  battery::begin();
  enc::begin();
  ui::begin(&joyc);
  control::begin(&joyc);
  if (!rclink::begin()) ui::toast("Error ESP-NOW");
  Serial.printf("RC JoyC V4 emisor %s\n", FW_VERSION);
  nextCtrl = millis();
}

void loop() {
  const uint32_t now = millis();
  enc::poll(now);
  rclink::poll(now);

  if ((int32_t)(now - nextCtrl) >= 0) {
    nextCtrl += CONTROL_PERIOD_MS;
    if ((int32_t)(now - nextCtrl) > (int32_t)CONTROL_PERIOD_MS) nextCtrl = now;  // sin ráfagas
    control::tick(now);
    ui::pushRow();
  }
  if ((int32_t)(now - nextBat) >= 0) {
    nextBat = now + 50;
    battery::update();
  }
  ui::update(now);
}
