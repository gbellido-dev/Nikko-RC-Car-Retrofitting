// Configuración de hardware del emisor. Pines y registros PROVISIONALES:
// confirmarlos con el monitor I2C y el pinout real (README §5 y §6).
#pragma once
#include <stdint.h>

#define FW_VERSION "0.2.0"

// --- Pines ESP32-C3 SuperMini ---------------------------------------------
// Evitar GPIO 2, 8 y 9 (strapping / LED / BOOT).
constexpr int PIN_SDA = 4;
constexpr int PIN_SCL = 5;
// GPIO 6, 7 y 10 quedan libres (antes encoder).
constexpr int PIN_VBAT = 0;  // ADC1_CH0, divisor 100k/47k desde B+

constexpr uint32_t I2C_HZ = 400000;

// --- JoyC (M5Stack U079) ---------------------------------------------------
constexpr uint8_t JOYC_ADDR = 0x38;
constexpr uint8_t OLED_ADDR = 0x3C;

constexpr uint8_t REG_RGB_R = 0x20;
constexpr uint8_t REG_RGB_G = 0x21;
constexpr uint8_t REG_RGB_B = 0x22;
constexpr uint8_t REG_FIRST = 0x60;  // 0x60..0x64 se leen en cada ciclo
constexpr uint8_t NUM_REGS = 5;      // LX, LY, RX(?), RY, botones

// Índices dentro del bloque 0x60..0x64
constexpr uint8_t IDX_LX = 0, IDX_LY = 1, IDX_RX = 2, IDX_RY = 3, IDX_BTN = 4;
// Ejes usados para conducir. El PDF oficial repite 0x62/0x63: verificar.
constexpr uint8_t IDX_THROTTLE = IDX_LY;  // palanca izquierda, vertical
constexpr uint8_t IDX_STEER = IDX_RX;     // palanca derecha, horizontal

constexpr uint8_t BTN_MASK_RIGHT = 0x01;  // bit 0 (PDF), verificar
constexpr uint8_t BTN_MASK_LEFT = 0x10;   // bit 4 (PDF), verificar
constexpr uint8_t JOYC_AXIS_MAX = 200;    // valores normalizados 0..200
constexpr uint8_t JOYC_MAX_ERRORS = 3;    // lecturas fallidas seguidas => entrada inválida

// --- Navegación con las palancas (sin encoder) -----------------------------
constexpr float NAV_THRESHOLD = 0.5f;   // deflexión para dar un paso
constexpr float NAV_RELEASE = 0.3f;     // volver por debajo para rearmar
constexpr float NAV_FAST = 0.9f;        // a fondo: repetición rápida
constexpr uint32_t NAV_REPEAT_DELAY_MS = 450;
constexpr uint32_t NAV_REPEAT_MS = 180;
constexpr uint32_t NAV_REPEAT_FAST_MS = 70;
constexpr bool NAV_INVERT_Y = false;    // si arriba baja en las listas
constexpr uint32_t LONG_PRESS_MS = 600;

// --- Batería del mando (1S) ------------------------------------------------
constexpr float VBAT_DIVIDER = (100.0f + 47.0f) / 47.0f;
constexpr uint16_t VBAT_PRESENT_MIN_MV = 2500;  // por debajo: divisor no montado
constexpr uint16_t VBAT_LOW_MV = 3700;
constexpr uint16_t VBAT_CRIT_MV = 3300;

// --- Tiempos ---------------------------------------------------------------
constexpr uint32_t CONTROL_PERIOD_MS = 10;   // 100 Hz
constexpr uint32_t LINK_TIMEOUT_MS = 300;    // sin telemetría => sin enlace
constexpr uint32_t TELEM_STALE_MS = 1000;    // datos RX caducados
constexpr uint32_t ARM_HOLD_MS = 2000;
constexpr uint32_t ARM_ACK_TIMEOUT_MS = 500;
constexpr uint32_t UI_FRAME_MS = 100;
constexpr uint32_t TOAST_MS = 1500;
