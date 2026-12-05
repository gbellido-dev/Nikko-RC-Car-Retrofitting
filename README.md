# Nikko RC Car Retrofitting

Reconversión de un coche RC Nikko con electrónica moderna: emisora propia basada en M5Stack JoyC + ESP32-C3, enlace ESP-NOW y receptor ESP32-C3 con ESC y servo estándar.

| Carpeta / documento | Contenido |
|---|---|
| [RC_JoyC_V4/README.md](RC_JoyC_V4/README.md) | Documentación integral del mando V4: componentes, cotas, alimentación, API I2C del JoyC, estados, menús, ESP-NOW y plan de pruebas |
| [RC_JoyC_V4/RECEPTOR.md](RC_JoyC_V4/RECEPTOR.md) | ESC KYRC 40A, servo D1090PL y conexión propuesta del receptor |
| [RC_JoyC_V4/LEEME.md](RC_JoyC_V4/LEEME.md) | Impresión y montaje mecánico |
| `RC_JoyC_V4/*.stl`, `RC_JoyC_V4.scad` | Piezas imprimibles y fuente paramétrica OpenSCAD |
| `RC_JoyC_V4/referencias/` | Fichas y planos de los componentes |
| [firmware/README.md](firmware/README.md) | Firmware del emisor (PlatformIO), protocolo ESP-NOW y contrato del receptor |

**Estado:** coche prototipo funcionando (6 × NiMH, ESC KYRC 40A, servo D1090PL). Mando: diseño mecánico V4 listo para imprimir como prototipo; firmware del emisor v0.1 escrito, pendiente de compilar y probar en hardware; receptor pendiente.
