# Receptor del coche — ESC y servo seleccionados

**Revisión:** 5 de diciembre de 2026 · **Estado:** componentes elegidos a partir de fichas comerciales; sin medir ni ensayar.

Complementa la sección 2 del [README](README.md). Recoge lo que muestran las capturas aportadas y las precauciones que se derivan de ello.

**Prototipo en funcionamiento:** el coche ya circula con este ESC, este servo y una batería de **6 × NiMH 1,2 V (7,2 V nominal, ~8,4 V recién cargada)**, dentro del rango 5–9 celdas NiMH del ESC.

## 1. ESC KYRC 40A con escobillas

![ESC](referencias/ESC_conexiones.jpg)

| Dato | Valor | Procedencia / observación |
|---|---|---|
| Tipo | ESC bidireccional para motor con escobillas | Ficha |
| Corriente adelante | 40 A continua, 160 A pico | Ficha |
| Corriente marcha atrás | 20 A continua, 80 A pico | Ficha |
| Batería admitida | 2–3S LiPo o 5–9 celdas NiMH | Etiqueta de la carcasa (foto) |
| BEC | 6 V, **2 A** según etiqueta; **3 A** según texto de la ficha | Discrepancia: asumir 2 A hasta medir |
| Modos | Unidireccional / dos vías / escalada (crawler) | Ficha; selección por puente o conector "Motor mode", comprobar manual |
| Conectores | JST rojo para batería y motor, cable servo de 3 hilos (señal/+/−), interruptor externo | Foto |
| Longitudes de cable | Potencia ~100 mm, señal ~220 mm, total 350 mm | Foto |
| Tamaño | La ficha indica 70 × 100 × 35 mm, incompatible con el tamaño aparente de la carcasa | Probable medida del embalaje; medir la unidad real |
| Uso previsto | Camión monstruo, short course, oruga, tanque 1:16–1:18 | Ficha |

Referencias: [especificaciones 1](referencias/ESC_especificaciones_1.jpg), [especificaciones 2](referencias/ESC_especificaciones_2.jpg), [conexiones](referencias/ESC_conexiones.jpg), [manual](referencias/ESC_manual.jpg).

**Consecuencias para el proyecto**

- Batería del prototipo: 6 × NiMH, dentro del rango del ESC. Seleccionar el modo NiMH del ESC si tiene corte por baja tensión, para que no corte como si fuera LiPo.
- La corriente del motor original del Nikko no está medida. Comprobar que el motor es de escobillas y medir su consumo en bloqueo antes de confiar en el margen de 40 A.
- El modo de trabajo (con o sin marcha atrás, freno) cambia el significado de la señal neutra. El firmware del receptor no debe suponer que "sin pulso" o "1500 µs" equivalen a freno; definir el failsafe tras leer el manual (ver README §8).
- Muchos ESC de este tipo capturan el punto neutro al encenderse. El receptor debe emitir neutro desde el arranque y el ESC encenderse con el gatillo/palanca en reposo; verificar con el manual.

## 2. Servo digital 9 g D1090PL

![Servo](referencias/Servo_cotas.jpg)

| Dato | Valor | Procedencia / observación |
|---|---|---|
| Modelo | D1090PL, digital, 9 g | Plano; la foto de producto muestra una etiqueta parecida, confirmar en la unidad |
| Par máximo | 1,8 kgf·cm | Etiqueta |
| Cuerpo | 23 × 12 × 24 mm (28,5 mm hasta el piñón) | Plano |
| Pestañas | 32 mm de longitud total, agujeros a 27 mm entre centros | Plano |
| Pestaña a base | 17,2 mm | Plano |
| Accesorios | Tres brazos (cruz, doble, simple) y tornillos | Foto |
| Tensión de trabajo | **No indicada en las capturas** | Típico 4,8–6 V en servos 9 g, sin confirmar |
| Velocidad, ángulo, piñón | No indicados | Medir / pedir ficha |

Referencias: [foto](referencias/Servo_foto.jpg), [cotas](referencias/Servo_cotas.jpg).

**Consecuencias para el proyecto**

- El BEC del ESC da 6 V, el límite superior habitual de un servo 9 g. Confirmar la tensión máxima del D1090PL antes de conectarlo directamente al BEC.
- 1,8 kgf·cm es poco par para dirección si las ruedas delanteras del Nikko son pesadas o la geometría tiene fricción. Medir el esfuerzo de giro con el coche apoyado en el suelo; si no basta, valorar un servo de más par con las mismas cotas.
- Las cotas permiten diseñar el soporte de dirección del chasis (pendiente: requiere medidas del Nikko).
- Limitar por software los extremos del servo a lo que permita la mecánica de dirección (menú Servo, README §9) para no forzarlo contra los topes.

## 3. Conexión propuesta del receptor (no validada)

```mermaid
flowchart LR
  BAT[Batería coche 6 × NiMH 7,2 V] --> ESC[ESC KYRC 40A]
  ESC --> MOT[Motor con escobillas]
  ESC -->|BEC 6 V| SERVO[Servo D1090PL]
  ESC -->|BEC 6 V| REG[Regulador 5 V o 3,3 V dedicado]
  REG --> RX[ESP32-C3 receptor]
  RX -->|PWM 50 Hz, 3,3 V| ESC
  RX -->|PWM 50 Hz, 3,3 V| SERVO
  BAT --> DIV[Divisor ADC dimensionado para 3S] --> RX
```

| Señal | Propuesta | Comprobación pendiente |
|---|---|---|
| Alimentación ESP32 | Regulador dedicado desde el BEC | El SuperMini suele llevar un LDO con tensión máxima de entrada cercana a 6 V; no alimentar su pin 5V con 6 V sin identificar el regulador de la unidad |
| Masa | Común entre ESC, servo y ESP32 | Un único punto de masa, cables de potencia separados de la señal |
| Señal ESC | GPIO con LEDC a 50 Hz, 1000–2000 µs | Confirmar que el ESC acepta lógica de 3,3 V; si no, adaptador de nivel |
| Señal servo | GPIO con LEDC a 50 Hz | Igual; los servos digitales admiten a veces más frecuencia, no usarla sin ficha |
| Batería coche | Divisor 100 kΩ / 22 kΩ + 100 nF | 6 × NiMH a ~8,7 V máx. → 1,57 V en el ADC (admitiría hasta 3S); factor 122/22 = 5,545; calibrar con multímetro |

El protocolo que debe cumplir el receptor está en [firmware/README.md](../firmware/README.md#contrato-que-deberá-cumplir-el-receptor). Los pines GPIO concretos del receptor se fijarán al escribir su firmware; evitar los pines de arranque (strapping) del ESP32-C3 para las salidas PWM, de modo que el ESC no reciba pulsos espurios durante el reinicio.

## 4. Pruebas añadidas al plan (README §12)

- [ ] Leer el manual del ESC: selección de modo, calibración de neutro y recorrido, comportamiento sin señal, corte por baja tensión (LiPo/NiMH).
- [ ] Medir la tensión real del BEC en vacío y con el servo bloqueado; confirmar que el servo la tolera.
- [ ] Identificar el regulador del SuperMini receptor y elegir su alimentación.
- [ ] Medir consumo del motor Nikko.
- [ ] Con las ruedas en el aire, comprobar neutro, límites y failsafe del ESC con el receptor.
- [ ] Medir el par necesario para la dirección y diseñar el soporte del servo.
