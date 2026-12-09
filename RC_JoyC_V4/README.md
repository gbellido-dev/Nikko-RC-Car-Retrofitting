# Mando RC JoyC V4 — documentación integral del proyecto

**Revisión documental:** 9 de diciembre de 2026 · **CAD:** V5.2 «fino», todos los cantos redondeados: cuerpo de 25 mm, dos cúpulas de 32,3 mm sobre las palancas y un realce de 28 mm para la pantalla, sobre la batería; sin encoder · **Estado:** prototipo mecánico, electrónica y firmware pendientes de integración y ensayo físico.

![Vista del modelo CAD](vista_assembly.png)

Este documento reúne las decisiones tomadas durante el diseño del mando, las cotas disponibles, la especificación funcional del software y las instrucciones para continuar el proyecto. Las piezas suministradas corresponden a la V4, no a las versiones Nikko anteriores. Los valores propuestos no constituyen resultados de ensayos físicos.

## 1. Objetivo y evolución

Construir una emisora RC de dos canales, de formato compacto tipo Nikko, para controlar un coche con dos palancas proporcionales de retorno al centro, una vertical (aceleración, frenado y marcha atrás) y otra horizontal (dirección). El emisor y receptor se comunicarán por ESP-NOW de manera bidireccional, sin router. Debe ser posible configurar el servo y la señal del ESC desde la pantalla, emparejar distintos vehículos, consultar su telemetría y conservar perfiles al apagar.

| Versión | Diseño | Dimensiones del cuerpo |
|---|---|---|
| V1 | Dos HW-504, XIAO ESP32-C3 | 158 × 100 × 35 mm |
| V2 | Compacta, mismos componentes | 138 × 88 × 33 mm |
| V3 | Fijaciones revisadas, USB inferior, insertos y guías de cables | 138 × 88 × 33 mm |
| V4 | JoyC completo, SuperMini con antena, cargador independiente | 126 × 96 × 31 mm |

La V4 sustituye los HW-504 por el módulo M5Stack JoyC disponible y el XIAO por el ESP32-C3 SuperMini seleccionado. El objetivo inicial de 120 × 80 × 30 mm se amplió para disponer de espacio para el OLED, el encoder y los conectores. El grosor del cuerpo no incluye palancas, guías, ruleta ni antena.

## 2. Componentes y lista de materiales

| Componente | Cantidad | Selección / condición |
|---|---:|---|
| M5Stack Hat JoyC U079 | 1 | Reutilizar: dos joysticks, pulsadores, STM32, 24 LED RGB. **Sin su celda**: se retira la batería original y el JoyC se alimenta a 5 V desde el interruptor general |
| Batería LiPo 1S | 1 | **603450, 1200 mAh, 52 × 35 × 6 mm**, 3,7 V nominal / 4,2 V máx., conector JST. Debe llevar **placa de protección (PCM)**: confirmarlo con el vendedor. Envolvente máxima del alojamiento 35 × 52 × 7 mm |
| ESP32-C3 SuperMini | 1 | Variante con conector de antena externa; USB-C para firmware |
| Antena 2,4 GHz y latiguillo | 1 | Conector de panel SMA/RP-SMA según unidad, no intercambiarlos sin comprobar compatibilidad |
| Cargador y elevador LX-LCBST | 1 | USB-C exclusivamente para carga, salida ajustable a 5 V |
| OLED SSD1306 | 1 | 0,96 pulgadas, 128 × 64, bicolor amarillo/azul, 4 pines I2C |
| Interruptor general | 1 | Palanca miniatura **MTS-202 (DPDT, ON-ON, con enclavamiento)**, 6 pines; polo 1 corta 5 V a las cargas, polo 2 corta el divisor. **No usar MTS-223** (retorno automático) |
| Resistencias 100 kΩ y 47 kΩ | 1 de cada | Divisor de tensión de batería del mando |
| Condensador 100 nF | 1 | Filtrado ADC |
| Tornillería M2/M3, insertos, arandelas, tuercas y cable | Según montaje | Ver [montaje mecánico](LEEME.md) |
| ESP32-C3 receptor | 1 | Fuera de la carcasa; alimentación por regulador dedicado, ver [RECEPTOR.md](RECEPTOR.md) |
| ESC KYRC 40A con escobillas | 1 | 2–3S LiPo / 5–9 NiMH, BEC 6 V (2 A etiqueta / 3 A ficha); ver [RECEPTOR.md](RECEPTOR.md) |
| Servo digital 9 g D1090PL | 1 | 1,8 kgf·cm, 23 × 12 × 24 mm; tensión máxima por confirmar; ver [RECEPTOR.md](RECEPTOR.md) |
| Batería del coche | 1 | 6 × NiMH 1,2 V (7,2 V), prototipo funcionando |

No se incluye buzzer ni LEDs externos en la configuración base; se comentaron como opciones, pero se decidió dedicar el RGB del JoyC al estado de enlace y armado y mostrar batería en el OLED. No se requiere otro módulo de radio.

## 3. Medidas y diseño mecánico

Sistema CAD: X horizontal, Y+ hacia el canto superior, Z+ hacia el frontal. Unidades mm. Las cotas del código editable son la referencia para fabricar las piezas suministradas.

| Elemento | Cota | Procedencia / estado |
|---|---|---|
| Cuerpo | 126 × 102 × 25 (base 19 + tapa 6); cúpulas Ø36 hasta 32,3; las palancas sobresalen 18 sobre las cúpulas | V5.0 |
| Pared / suelo / tapa | 2,5 / 2,8 / 2,8 | CAD; cantos redondeados (V5.2) |
| Radio de esquinas | 10 | CAD |
| Holgura nominal del labio | 0,35 por lado | CAD |
| JoyC, envolvente del plano | 106 × 57 × 49,1 (con palancas y portabatería) | Plano aportado; ficha web indica 100 × 55 × 50, por lo que verificar físicamente |
| Centros de joysticks | 66 | Plano JoyC |
| Diámetro exterior de cada joystick | 40 | Plano JoyC |
| Fijaciones JoyC | 28 × 38, fila superior a 5 del borde | Plano; diámetro real por medir |
| Altura frontal JoyC respecto a su base | 34 | Plano |
| Altura de apoyo JoyC en carcasa | Z = 6,3 (3,5 sobre el suelo para los pines pasantes). **Exige desoldar el portapilas del JoyC** | V5.0, provisional |
| ESP32 | 22,52 × 18 | Medida facilitada; altura y conector por verificar |
| LX-LCBST | 23,5 × 19 | Cota comercial provisional; orientación y posición USB estimadas |
| OLED PCB | 27,5 × 27,8 | Plano aportado |
| OLED panel | 26,7 × 19,26 | Plano |
| OLED área visible / activa | 23,744 × 12,864 / 21,744 × 10,864 | Plano |
| OLED fijaciones | 23,5 × 23,8, agujeros Ø2 | Plano |
| OLED ventana CAD | 24,2 × 13,3, desplazada +2,098 en Y desde centro PCB | CAD |
| Interruptor | Taladro Ø6,4 en el canto superior (x = −44, z = 10); cuerpo 11,6 × 12,8 × 10,2 + pines 4 | V4.2, cotas del plano del fabricante; comprobar rosca y longitud del casquillo |
| Antena | Ø6,6 en el canto superior (x = 44, z = 10); asiento reforzado de unos 3,6 | CAD, provisional |
| USB-C (dos huecos) | 13,8 × 8 en los costados (CHARGE izquierda, PROG derecha), alivio exterior 16 × 9,5 | V5.0, incluye espacio para clavija |
| Abertura indicación carga | 7 × 3 | CAD, posición LED provisional; guía de luz no incluida |
| Alojamiento batería | 53,2 × 36,2 interior en la franja superior, lado largo en X, nervios de 4 mm, ranura de 14 mm hacia el cargador; brida impresa a z = 11,3 | V5.0 (603450 de 35 mm de ancho) |

### V5.0: versión fina

Para bajar el mando de 44 a 25 mm, el JoyC baja casi al suelo (z = 6,3) y todo lo demás sale de debajo de él:

- **Franja superior** (de izquierda a derecha): cargador con su USB-C en el costado izquierdo, batería 603450 tumbada a lo largo, ESP32 con su USB-C en el costado derecho. Interruptor y antena siguen en el canto superior.
- **Pantalla** (V5.1) sobre la batería, bajo un realce propio de 34 × 34,5 mm que sube a 28 mm, con chaflán como las cúpulas. Ventana con esquinas de radio 2 y canto exterior redondeado de radio 1,6. Bajo el PCB del OLED quedan 6,3 mm sobre la brida de batería para el conector y los cables.
- Sin rótulos en la cara superior (V5.1).
- **Cantos redondeados (V5.2)**: canto superior de la tapa R3, cúpulas de las palancas R2,5 con acuerdo cóncavo R2 en su base, realce de la pantalla R1,5 con acuerdo R2, borde exterior de las ranuras R1 y canto inferior de la base R1,5. Parámetros `top_round`, `pod_round`, `oled_round`, `pod_fillet`, `slot_round`, `base_round`.
- **Cúpulas**: solo la zona de las palancas sube a 32,3 mm (joystick + eje + palanca necesitan 26 mm sobre el PCB del JoyC). Ø36 con chaflán; las ranuras están en ellas.
- El cuerpo crece de 96 a 102 mm de fondo para que quepa la batería de 35 mm sobre el JoyC.
- **Hay que desoldar el portapilas del JoyC** (15 mm bajo su PCB). Debajo del JoyC solo quedan 3,5 mm para los pines pasantes: recortarlos a ras si sobresalen más.
- Tornillos de la carcasa M3×18 (antes ×25).

### Distribución y fijaciones

![Distribución de componentes](vista_interior.png)

![Vista explosionada](vista_exploded.png)

| Elemento | Fijación |
|---|---|
| JoyC | Cuatro postes con agujero piloto Ø1,65, tornillos M2 provisionales; queda totalmente cubierto por la tapa |
| OLED | Cuatro postes colgados de la tapa, con rebaje para no tocar el cristal; fijar por PCB |
| ESP32 y cargador | Cunas independientes, dos clips por placa; evitar componentes y soldaduras |
| Batería | Franja superior, entre cargador y ESP32 (V5.0); espuma adhesiva de 1 mm y brida `bat_strap.stl` con dos tornillos M2. Acceso quitando solo la tapa |
| Antena | Conector de panel roscado y arandelas |
| Interruptor | Casquillo roscado por el taladro Ø6,4 con tuerca y arandela por fuera; la arandela de lengüeta antigiro puede doblarse plana o quitarse |
| Carcasa | Cuatro insertos M3 al pie de las columnas de la tapa, piloto Ø4,2 × 5,2; tornillos M3×18 desde el fondo (V5.0) |
| Cableado | Guías de cable; divisor de batería en el propio cableado (termorretráctil) o en el interruptor; mantener separado de palancas y tornillos |

![Base](vista_base.png)
![Interior de la tapa](vista_front_inside.png)

![Alojamiento de batería, brida con gancho, JoyC transparente](vista_bateria.png)

### Restricción de los joysticks

Se conservan los mecanismos y pulsadores del JoyC. **V4.4:** la tapa superior es una caja cerrada (estilo Nikko) que cubre toda la electrónica, y las ranuras limitadoras están talladas en la propia tapa. Alrededor de cada ranura la tapa engrosa a 5 mm por dentro, con la misma geometría que el antiguo `gate_deck` (V4.6: piel de 2,8 mm a z = 41,2–44, ranuras estrechas para palancas finas). Desaparecen `gate_deck`, `center_cover`, columnas y tornillos M3×8. Los anillos RGB del JoyC quedan casi tapados: solo se ve luz por los extremos de las ranuras.

- **V4.6, palancas finas tipo Nikko (`lever.stl`, ×2):** se retira el plástico original de cada stick del JoyC (cúpula + capuchón) y se encaja en el eje desnudo una palanca impresa: cubo Ø9 × 5 con alojamiento para el eje, varilla Ø5 y bola Ø8. Sobresale 18 mm de la tapa.
- Izquierda vertical, derecha horizontal. Ranura estrecha 6,2 × 18 mm en la piel de la tapa (2,8 mm), que actúa sobre la varilla: ≈±4° en el eje bloqueado; en el eje libre la palanca llega a ±28° sin tocar (topa hacia ±35°, el tope real lo pone el propio joystick).
- **Medidas supuestas, hay que medir:** sección del eje desnudo 3,6 × 2,6 mm, profundidad 4,5 mm, base del eje a 16,7 mm sobre el PCB del JoyC (`stem_hole`, `stem_depth`, `stem_z`). `gauge.stl` son tres cubos de prueba con el alojamiento a −0,2 / nominal / +0,2 mm (marcados con 1, 2 y 3 puntos) para elegir el ajuste. Si el eje es redondo, con estrías o en D, hay que cambiar el alojamiento: mándame foto o medida.
- Parámetros: `top_z`, `slot_play`, `slot_travel`, `lever_rod_d`, `lever_above`. `joy_caps = true` muestra los plásticos originales en la maqueta. Los anillos RGB quedan tapados. Los ejes no usados se ignoran también por software.

### Impresión y montaje

PETG, 0,20 mm de capa, cuatro perímetros, 25–35 % de relleno, cinco capas superiores e inferiores. Base plana sobre cama; tapa (`front.stl`) ya orientada **con la cara exterior hacia arriba** (V5.0, por las cúpulas), apoyada en el labio y las cuatro columnas: soportes solo en el interior (bajo la piel y dentro de las cúpulas), la cara vista no los toca; galgas planas. Usar soportes locales en huecos laterales si se necesitan. Imprimir primero `gauge.stl`, `gauge_ports.stl` y `joy_gauge.stl`. Ajustar `top_z` y `gate_width` según las galgas antes de imprimir `front.stl` (tapa). Revisar longitudes de tornillos e insertos con las unidades reales. Procedimiento detallado en [LEEME.md](LEEME.md).

## 4. Alimentación y puertos USB

Dos USB-C independientes en los costados (V5.0): CHARGE en el izquierdo y PROG en el derecho (visto de frente). No utilizar el USB de programación para cargar la batería.

**V4.1: la celda del JoyC no se usa.** Se retira y se sustituye por una LiPo 1S externa de 1000–1200 mAh conectada al cargador. Así el interruptor general apaga **todo** el mando (ESP32, JoyC, OLED y encoder), y no solo el ESP32.

```mermaid
flowchart LR
  USB[USB-C CHARGE 5 V] --> C[LX-LCBST<br/>cargador + elevador]
  B[LiPo 1S 1000-1200 mAh<br/>con PCM] <-->|B+ / B-<br/>siempre conectada| C
  C -->|VO+ 5 V| S1[Interruptor polo 1]
  S1 -->|5 V conmutado| ESP[ESP32-C3 pin 5V]
  S1 -->|5 V conmutado| J[JoyC 5 V]
  ESP -->|3V3| O[OLED]
  B -->|B+| S2[Interruptor polo 2] --> D[Divisor 100k/47k] -->|GPIO0| ESP
  PROG[USB-C PROG] --> ESP
```

**Dónde va el interruptor: en la salida de 5 V (VO+) del LX-LCBST, no entre la batería y el cargador.**

- La batería debe quedar siempre unida a `B+`/`B-` del cargador. Así se carga por USB-C con el mando apagado, y la protección de la celda y del cargador siguen actuando. Cortar entre la celda y `B+` impediría cargar estando en OFF y dejaría el cargador sin celda mientras está activo.
- Con el interruptor en VO+, en OFF quedan sin alimentación el ESP32, el JoyC y el OLED.
- **El segundo polo** desconecta el divisor de medida de B+. En OFF, la batería no inyecta tensión en el GPIO0 del ESP32 apagado y se elimina el consumo del divisor (~28 µA).
- **Consumo en OFF:** el elevador del LX-LCBST sigue activo con la salida en vacío. Hay que medir la corriente de la batería con el mando apagado. Con 0,5 mA, una celda de 1200 mAh se vaciaría en unos 100 días; por eso la celda debe llevar PCM (corte por sobredescarga), o debe usarse la variante del módulo con protección contra descarga. Si el consumo resultara alto, cargar el mando antes de guardarlo mucho tiempo.
- **Conexión del interruptor MTS-202** (dos polos, 6 pines en dos columnas de tres; el central de cada columna es el común):

  | Pin | Polo 1 (5 V) | Polo 2 (medida) |
  |---|---|---|
  | Común (central) | VO+ del LX-LCBST | B+ de la batería |
  | Extremo «ON» | 5 V a ESP32 y JoyC | Divisor 100 kΩ |
  | Extremo «OFF» | Sin conectar | Sin conectar |

  En un ON-ON la palanca une el común con el pin del lado contrario a donde apunta. Comprobar con el multímetro en continuidad qué extremo conduce en cada posición antes de soldar. La masa (VO−/B−) no pasa por el interruptor. 2 A a 250 V CA es margen de sobra para ~0,6 A a 5 V.
- **Programar con el interruptor en OFF:** el USB PROG alimenta el ESP32 (y, a través del pin 5V, al JoyC y al OLED) sin juntarse con la salida del elevador. No programar con el interruptor en ON salvo que se haya comprobado que el SuperMini aísla VBUS de su pin 5V.
- **JoyC:** retirar la celda (o desoldar sus contactos), dejar su interruptor original en ON o puentearlo, y alimentarlo por el pin de 5 V de entrada del conector HAT. Confirmar ese pin en el esquema de M5Stack antes de conectar. No dejar el cargador interno del JoyC conectado a ninguna celda.
- **Presupuesto de potencia:** ESP32-C3 con radio (picos de unos 350 mA), 24 LED RGB a brillo reducido de un solo color, OLED y STM32 suman menos de unos 0,6 A a 5 V (≈3 W), dentro de los 5 W anunciados del elevador. Autonomía estimada del orden de 3–5 h con 1200 mAh; está por medir.

### LX-LCBST

Según las fotografías comerciales aportadas: entrada recomendada 5 V (rango anunciado 4,2–6,5 V), carga 1S a 4,2 V, hasta 1 A programable, salida ajustable 4,2–28 V y potencia máxima anunciada 5 W. La salida real y corriente sostenible deberán medirse. Terminales: `B+`, `B-` para celda; `VO+`, `VO-` para salida; `IN+`, `IN-` para entrada alternativa. LED rojo/azul indican carga/fin según vendedor; comprobar comportamiento real. El potenciómetro visible ajusta la tensión de salida, no la corriente de carga.

**Condiciones antes de conectar:**

- Usar una LiPo 1S con placa de protección (sobrecarga, sobredescarga, cortocircuito). La corriente de carga del módulo (hasta 1 A) es ≤ 1C para 1000–1200 mAh; confirmar en la ficha de la celda que admite esa corriente. A 1 A el cargador lineal disipa ~1,3 W junto a la celda: medir temperatura y, si se calienta, bajar la corriente con la resistencia de programación del módulo.
- No puentear el punto T ni modificar protecciones sin esquema fiable. Usar una única ruta de carga y una celda en buen estado.
- Ajustar la salida a 5 V con multímetro antes de conectar y verificar estabilidad con carga y picos del ESP32/RGB.
- Cargar con mando apagado hasta verificar si existe power path y terminación correcta de carga. Programar con el interruptor en OFF (desconecta la salida del elevador); no conectar dos fuentes de 5 V directamente.
- Comprobar que el interruptor corta todos los consumos del mando (JoyC, ESP32, OLED y divisor). Medir la corriente de batería en OFF, que se debe al elevador en reposo.
- Confirmar niveles I2C y pull-ups; si el JoyC opera con lógica de 5 V, emplear adaptación de nivel bidireccional. Los GPIO del ESP32 no toleran 5 V.
- Mantener la celda y el cargador aislados de tornillos, cables pelados y calor; medir temperatura durante carga y operación antes de usar carcasa cerrada. La autonomía no está medida.

## 5. Conexiones propuestas del emisor

| Señal | ESP32-C3 SuperMini |
|---|---|
| Alimentación regulada | 5V, a través de interruptor/aislamiento |
| Masa común | GND (comprobar topología de protección antes de cablear) |
| I2C SDA | GPIO 4 |
| I2C SCL | GPIO 5 |
| OLED VCC | 3V3 |
| GPIO 6 / 7 / 10 | Libres (encoder eliminado en V4.7) |
| Medida batería | GPIO 0, ADC1 |

Asignación provisional para la variante de SuperMini de la foto, no para el antiguo XIAO. Confirmar pinout real y pines reservados; no conectar VCC del JoyC sin verificar. Alimentar encoder a 3,3 V para evitar pull-ups a 5 V. El HW-040 es digital, no analógico, a pesar de la descripción comercial.

## 6. API I2C del JoyC y diagnóstico

Fuentes oficiales [producto U079](https://docs.m5stack.com/en/hat/Hat_JoyC) y [protocolo I2C](https://m5stack.oss-cn-shenzhen.aliyuncs.com/resource/docs/protocol/U079/U079_I2C_PROTOCOL_EN.pdf), revisadas para esta compilación. STM32F030F4, dirección de 7 bits `0x38`, velocidad recomendada 100–400 kHz. OLED normalmente `0x3C` (confirmar con escáner). 12 RGB por joystick, 24 total; se documenta un color común y no direccionamiento individual.

| Registro hexadecimal | Tipo | Función |
|---|---|---|
| 20,21,22 | R/W | RGB, un byte por componente |
| 51–54 | R | Valores RAW LX, LY, RX, RY |
| 60,61 | R | LX, LY normalizados 0–200 |
| 62,63 | R | RX esperado, RY; verificar en hardware |
| 64 | R | Pulsadores; PDF: bit 0 derecho, bit 4 izquierdo, activo a 1 |
| 70–71 / 72–73 | R | Ángulos izquierdo/derecho, 0–360°, byte alto primero |
| 74–75 / 76–77 | R | Distancias al centro, 0–100, byte alto primero |

El PDF oficial repite Right Y en 0x62 y 0x63. Se interpreta 0x62 como candidato a X derecho, pero es imprescindible comprobarlo moviendo cada palanca. También validar los bits reales de pulsadores. Se incluye [ejemplo de diagnóstico](diagnostico_joyc.ino) que imprime los registros sin controlar motor alguno. No asumir soporte de escritura RGB consecutiva sin prueba; el ejemplo escribe cada registro individualmente.

Lectura útil para conducir: 0x61 (aceleración) y previsiblemente 0x62 (dirección). Ignorar otros ejes para control pero mostrar los cuatro en diagnóstico. Centro nominal 100. Calibrar min/centro/max, inversión y zona muerta. Conversión ilustrativa 0/50/100/150/200 a 1000/1250/1500/1750/2000 µs (5 µs por paso), nunca imponer extremos sin validar servo/ESC y mecánica.

## 7. Batería y telemetría

Medir la celda antes del elevador: B+ → 100 kΩ → nodo ADC → 47 kΩ → referencia de masa compatible. Condensador 100 nF del nodo ADC a masa. El nodo va a GPIO0; el segundo polo del interruptor general desconecta el divisor de B+ con el mando apagado, para que no inyecte corriente al ESP32 apagado. Comprobar que no se puentea la protección de batería por una masa mal conectada. Tensión ADC máxima nominal a 4,2 V: 1,343 V. Factor de reconstrucción 147/47 = 3,12766. Usar lectura calibrada, atenuación adecuada (12 dB como punto de partida), filtrado y calibración con multímetro.

```text
Vbat = Vadc × (100 + 47) / 47
```

La estimación del porcentaje depende de química, carga y temperatura; no equivale a medida de capacidad. Curva inicial orientativa: 3,3 V = 0 %, 3,5 = 5 %, 3,6 = 10 %, 3,7 = 25 %, 3,8 = 45 %, 3,9 = 65 %, 4,0 = 80 %, 4,1 = 90 %, 4,2 = 100 %. Umbrales de aviso a definir y calibrar: bajo por debajo de ~3,7 V, recarga ~3,5 V, crítico ~3,3 V. No sustituir la protección física de batería por software. En crítico, ordenar detener/desarmar antes de pérdida de alimentación.

El receptor medirá su propia batería mediante divisor dimensionado para su tensión máxima (no reutilizar sin cálculo el divisor 1S). Enviará voltaje y estado al mando; el número de celdas y química se ajustarán en el perfil. Mostrar telemetría caducada como no disponible, no como dato válido. Los avisos de batería se muestran en OLED, no mediante los RGB del JoyC.

Pantalla principal propuesta (valores ficticios):

```text
RC-01  DISARMED  [LINK]
TX 3.92 V         68%
RX 7.84 V         78%
RSSI -54 dBm   100 Hz
ESC 0%    SERVO 0%
PULSAR: CONFIG
```

El OLED tiene zonas físicas fijas de color amarillo/azul. Adaptar tipografía y paginación a 128 × 64 reales; no se ha implementado la interfaz.

## 8. Control del vehículo y estados

| Acción | Control definitivo |
|---|---|
| Aceleración / marcha atrás | Palanca izquierda, eje Y |
| Dirección | Palanca derecha, eje X |
| Armar | Mantener pulsador izquierdo 2 s, solo con enlace y acelerador neutro |
| Desarmar | Pulsador derecho, inmediato |
| Navegar | Palanca izquierda abajo/arriba o derecha a los lados (solo desarmado); mantener repite |
| Seleccionar / confirmar | Apretar la palanca derecha (corta) |
| Retroceder | Mantener apretada la palanca derecha |
| Pairing | Exclusivamente desde menú OLED, desarmado |

| RGB JoyC (ambos anillos; con la tapa cerrada V4.4+ quedan tapados, el estado se ve en el OLED) | Estado |
|---|---|
| Apagado | Sin receptor conectado, fuera de búsqueda |
| Azul intermitente | Buscando receptores / pairing |
| Azul fijo | Conectado y desarmado |
| Amarillo intermitente | Solicitud de armado pendiente de confirmación |
| Verde fijo | Receptor confirma armado y enlace vigente |
| Rojo intermitente | Pérdida de enlace/failsafe |

Priorizar failsafe sobre otros estados; diferenciar arranque sin enlace de pérdida de enlace previamente establecido. No emplear RGB para avisos de batería.

### Máquina de estados y seguridad

```mermaid
stateDiagram-v2
  [*] --> Desarmado
  Desarmado --> Pairing: menú OLED
  Pairing --> Desarmado: selección/cancelar
  Desarmado --> ArmadoPendiente: enlace válido + neutro + pulsación 2 s
  ArmadoPendiente --> Armado: ACK de armado del receptor
  ArmadoPendiente --> Desarmado: rechazo/timeout
  Armado --> Desarmado: pulsador derecho / batería crítica
  Armado --> Failsafe: pérdida de enlace o entrada inválida
  Failsafe --> Desarmado: recuperación, sin rearmado automático
```

Arranque siempre desarmado. El receptor debe imponer la seguridad localmente incluso si el emisor desaparece: timeout objetivo 200 ms, ESC a estado seguro definido por su modelo y servo a posición segura calibrada. No asumir que neutro, frenado o ausencia de PWM son equivalentes en todos los ESC. No rearmar al reconectar. Ante fallo I2C, datos fuera de rango o lectura caducada, inhibir armado y detener con seguridad. Configuración y pairing solo desarmado. Calibración del ESC: confirmación específica y ruedas sin contacto con el suelo o transmisión desconectada. Comprobar que el pulsador de desarmado funciona con las guías y no depende del menú ni del refresco OLED.

## 9. Menús del OLED

Pantalla de inicio con estado de enlace/armado, baterías TX/RX, RSSI, frecuencia y valores de conducción. Las palancas navegan y editan con el coche desarmado (V4.7, sin encoder); desplazamiento vertical de opciones; almacenar cambios confirmados en memoria no volátil NVS. No escribir NVS continuamente durante la conducción.

| Menú | Opciones acordadas |
|---|---|
| Vehículo | Seleccionar vehículo; nuevo/guardar perfil; cambiar nombre; eliminar perfil |
| Pairing / ESP-NOW | Buscar receptores; seleccionar/emparejar; receptores guardados; desvincular; canal; frecuencia de envío; estadísticas (RSSI, pérdida, RTT si se mide) |
| Servo / dirección | Trimado; centro; límite izquierdo y derecho; inversión; EXPO; velocidad de giro |
| ESC / motor | Potencia máxima adelante y atrás; inversión; neutro; rampas aceleración/frenado; zona muerta; calibración ESC |
| Calibración JoyC | Calibrar joystick izquierdo/derecho; centro; zona muerta; comprobar pulsadores; monitor I2C |
| Batería | Voltaje y nivel TX/RX; tipo de batería RX; número de celdas; calibración ADC; umbrales de aviso |
| Sistema y seguridad | Failsafe; posición segura servo; brillo OLED y RGB; tiempo de apagado de pantalla; idioma; versión firmware; restaurar fábrica |

La configuración modifica señales y límites del receptor, no garantiza poder programar parámetros internos del ESC sin su protocolo específico. Aplicar límites seguros, confirmar cambios críticos, impedir calibraciones con vehículo armado. El tiempo de failsafe configurable debe tener límites seguros. Bajar el brillo RGB para reducir consumo, sin eliminar indicadores de seguridad.

Perfiles por coche: nombre, MAC, canal, identidad de receptor, parámetros ESC/servo, batería, calibración RX y versión de esquema. Ejemplo de demostración: coche 01 potencia adelante 100 %, atrás 50 %, trim +15 µs; coche 02 60 %, 30 %, trim −25 µs. No son ajustes reales de vehículos existentes.

## 10. Comunicación ESP-NOW y firmware futuro

| Parámetro | Propuesta |
|---|---|
| Radio | ESP-NOW 2,4 GHz |
| Frecuencia mando → receptor | 100 Hz objetivo (10 ms), a medir |
| Telemetría | Bidireccional, ritmo independiente menor; medir latencia y pérdida |
| Pairing | Búsqueda desde OLED y selección explícita; persistir receptor por MAC/perfil |
| Seguridad | Desarmado inicial, ACK de armado, timeout receptor objetivo 200 ms |
| Salida receptor | Señal ESC y servo apropiada al hardware; PWM RC típico solo como ejemplo |

Propuesta de implementación (pendiente): separar tareas de adquisición JoyC, control/seguridad, radio, telemetría y UI. Evitar que OLED, búsqueda o escritura NVS bloqueen el envío periódico. Tramas versionadas con tipo, identificador de sesión, contador de secuencia, aceleración, dirección, orden armar/desarmar; telemetría con ACK/estado real de armado, tensión, errores y datos de enlace. Validar emisor autorizado, formato, secuencia y antigüedad de trama. No tratar ACK de envío de radio como confirmación de armado: requiere ACK de aplicación. Usar tráfico unicast autenticado/cifrado cuando sea viable, claves por receptor, ventana de pairing explícita también en receptor, y nunca admitir comandos de control de un receptor/mandos no vinculados. Cambiar canal/frecuencia solo desarmado y verificar ambos extremos. RSSI debe proceder de metadatos de recepción y pérdida de contadores, no de números fijos.

Firmware del emisor v0.1 escrito en [firmware/emisor](../firmware/README.md), sin probar en hardware; receptor pendiente. El diagnóstico I2C incluido es solo un ejemplo para banco de pruebas, no controla el coche. Ver [diagnostico_joyc.ino](diagnostico_joyc.ino).

## 11. Inventario de archivos CAD y fabricación

Todos los STL están en mm. OpenSCAD es el formato fuente paramétrico original; no se ha generado STEP nativo. Convertir una malla STL a STEP no recupera los parámetros ni la geometría analítica original. Para editar, utilizar `RC_JoyC_V4.scad`.

| Archivo | Cantidad a imprimir | Función |
|---|---:|---|
| base.stl | 1 | Trasera con soportes, puertos y alojamiento de batería |
| front.stl | 1 | Tapa (V5.0): cubierta de 6 mm con dos cúpulas y sus ranuras, realce con la ventana OLED sobre la batería, labio y 4 columnas con insertos M3. Imprime boca arriba con soportes interiores |
| bat_strap.stl | 1 | Brida de batería: lengüeta bajo el gancho de la pared + un M2 (V4.4) |
| pcb_clip.stl | 4 | Clips de fijación de las placas USB |
| lever.stl | 2 | Palanca fina sobre el eje desnudo del joystick (V4.6); imprime de pie, cubo en la cama |
| joy_shim.stl | según ajuste | Arandela de 1 mm para el apoyo del JoyC |
| gauge.stl | 1 | Tres cubos de prueba del alojamiento del eje (V4.6) |
| gauge_ports.stl | 1 | Galga USB, antena, interruptor |
| joy_gauge.stl | 1 | Galga fijaciones JoyC |

**Piezas de montaje: de 21 (V4.2) a 9 (V4.7):** base, tapa, 2 palancas, brida y 4 clips (+ `joy_shim` si hace falta). La tapa absorbe limitadores, columnas, puente y tapa central; sin encoder no hay ruleta. Las galgas son piezas de prueba, no de montaje.

Otros archivos: `RECEPTOR.md` (ESC, servo y conexión propuesta del receptor), `LEEME.md` (montaje original), `VALIDACION.md` (informe digital anterior), `fitcheck.log` (resultado original CSG), cinco PNG de vistas CAD, `referencias/` (capturas y planos facilitados), `diagnostico_joyc.ino` (ejemplo de prueba), `VERIFICACION_PAQUETE.md` (comprobación de STL empaquetados). El ZIP contiene todos los archivos de esta tabla.

Exportación mediante OpenSCAD:

```bash
openscad -o base.stl -D 'part="base"' RC_JoyC_V4.scad
openscad -o front.stl -D 'part="front"' RC_JoyC_V4.scad
openscad -o bat_strap.stl -D 'part="bat_strap"' RC_JoyC_V4.scad
```

El parámetro `part` permite elegir todas las piezas; para visualizar conjunto usar `assembly`, para distribución `interior` y para despiece `exploded`. Ajustar `W`, `H`, `Z`, `top_z`, `joy_y`, `joy_z`, `gate_width`, `gate_length`, dimensiones de puertos y posiciones de PCB. La geometría de los componentes electrónicos en las vistas es una aproximación, no CAD de fabricante. Al editar, reexportar y volver a validar las piezas afectadas.

## 12. Validación y plan de pruebas

La revisión V4 anterior comprobó 18 mallas cerradas, orientación coherente, volumen positivo, una componente conexa por archivo y una intersección CSG vacía de las mitades antes de la junta intencionada. Se corrigió una interferencia detectada entre refuerzo de antena y soporte de encoder. Ver [informe original](VALIDACION.md) y [verificación de empaquetado](VERIFICACION_PAQUETE.md). No equivale a prueba de ajuste real ni a validación de esfuerzos.

- [ ] Medir con calibre el eje desnudo del joystick (sección, altura), recorrido, altura de guía, agujeros y apoyo JoyC.
- [ ] Imprimir las tres galgas y probar separadores/restrictores; confirmar retorno libre y pulsación en todos los puntos.
- [ ] Medir interruptor, antena, cargador, conectores USB, cableado e insertos.
- [ ] Ensayar montaje sin batería y sin forzar; comprobar acceso a tornillos y conexiones, posibles interferencias y estabilidad mecánica.
- [ ] Verificar batería, protección, corriente de carga, pinout JoyC, compatibilidad I2C, aislamiento de los dos USB y consumo en OFF.
- [ ] Ajustar elevador a 5 V y probar bajo carga; verificar temperatura, picos y autonomía.
- [ ] Escanear I2C y probar registros, ejes, pulsadores, LED y OLED. Calibrar ADC.
- [ ] Implementar y probar firmware TX/RX, perfiles, menú y pairing autorizado.
- [ ] Con coche sin contacto con suelo, comprobar señal neutra y límites ESC/servo, armado confirmado, desarmado inmediato y pérdida de señal/fallo I2C.
- [ ] Probar reconexión sin rearmado, batería baja, reinicios, latencia, tasa de paquetes, alcance y coexistencia con otros mandos.
- [ ] Validar mecánica y electrónica completa antes de conducir en zona segura.

## 13. Referencias y trazabilidad

- [M5Stack Hat JoyC U079](https://docs.m5stack.com/en/hat/Hat_JoyC): ficha, batería, API, ejemplos y plano. La cota de carcasa se basa en el plano aportado (no en el tamaño resumido de la ficha).
- [Protocolo I2C oficial JoyC](https://m5stack.oss-cn-shenzhen.aliyuncs.com/resource/docs/protocol/U079/U079_I2C_PROTOCOL_EN.pdf), registros y errata señalada arriba.
- [Ejemplo oficial Arduino JoyC](https://github.com/m5stack/M5-ProductExampleCodes/tree/master/Hat/JoyC/Arduino/JoyC).
- [OLED de AliExpress facilitado](https://a.aliexpress.com/_EudA3t4): selección 4 pines amarillo/azul; medidas del plano aportado.
- [Interruptor rectangular considerado en V1–V4](https://tienda.bricogeek.com/interruptores/200-interruptor-on-off-cuadrado.html): modelo final y funcionamiento permanente pendientes de confirmar.
- [Documentación ESP-NOW de Espressif](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-reference/network/esp_now.html): referencia para implementación futura.
- Fotografías y planos del usuario archivados en `referencias/`. [Plano JoyC](referencias/JoyC_plano.jpg), [ESP32](referencias/ESP32_antena.jpg), [cargador frontal](referencias/Cargador_frontal.jpg), [cargador reverso](referencias/Cargador_trasera.jpg), [OLED](referencias/OLED_plano.jpg), [ESC](referencias/ESC_conexiones.jpg), [servo](referencias/Servo_cotas.jpg). Los precios, stock y autonomía comentados en etapas previas no se consideran verificados ni vigentes y no son requisitos del proyecto.

**Conclusión:** el paquete conserva el diseño mecánico V4 y una especificación de referencia para desarrollar el mando. Es imprimible como prototipo, pero la puesta en servicio depende de las comprobaciones físicas, eléctricas y de firmware pendientes.
