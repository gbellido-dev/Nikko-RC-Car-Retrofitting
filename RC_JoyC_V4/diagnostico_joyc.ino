// Diagnostico I2C exclusivamente. ESP32-C3 SuperMini, Arduino.
// NO conecta ni controla un ESC o servo. No compilado ni probado en hardware.
// Antes de conectar verificar alimentacion, masas y niveles I2C del JoyC.
#include <Wire.h>
constexpr uint8_t JOYC = 0x38;
int leer(uint8_t reg) {
  Wire.beginTransmission(JOYC);
  Wire.write(reg);
  if (Wire.endTransmission() != 0) return -1;
  if (Wire.requestFrom(JOYC, uint8_t(1)) != 1) return -1;
  return Wire.read();
}
bool escribir(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(JOYC);
  Wire.write(reg); Wire.write(val);
  return Wire.endTransmission() == 0;
}
void setup() {
  Serial.begin(115200);
  Wire.begin(4, 5, 100000);
  // Azul tenue solo para probar RGB en banco.
  escribir(0x20, 0); escribir(0x21, 0); escribir(0x22, 16);
}
void loop() {
  int x1=leer(0x60), y1=leer(0x61), x2=leer(0x62), y2=leer(0x63);
  int b=leer(0x64);
  Serial.printf("60=%d 61=%d 62=%d 63=%d 64=%d", x1,y1,x2,y2,b);
  if (b >= 0) Serial.printf("  bit0=%d bit4=%d", b&1, (b>>4)&1);
  Serial.println();
  delay(100);
}
