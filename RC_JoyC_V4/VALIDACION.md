Archivo | Cerrada | Orientacion coherente | Componentes | Volumen mm3 | Dimensiones mm
--- | --- | --- | --- | --- | ---
base.stl | Si | Si | 1 | 66756.65 | 126.00 x 96.00 x 28.20
center_cover.stl | Si | Si | 1 | 2736.50 | 34.40 x 52.20 x 2.40
encoder_bar.stl | Si | Si | 1 | 438.12 | 35.40 x 5.20 x 2.50
front.stl | Si | Si | 1 | 22132.08 | 126.00 x 96.00 x 14.00
gate_horizontal.stl | Si | Si | 1 | 3215.73 | 46.00 x 59.00 x 5.00
gate_horizontal_wide.stl | Si | Si | 1 | 3177.26 | 46.00 x 59.00 x 5.00
gate_vertical.stl | Si | Si | 1 | 2341.30 | 26.00 x 59.00 x 5.00
gate_vertical_wide.stl | Si | Si | 1 | 2369.04 | 27.50 x 59.00 x 5.00
gauge.stl | Si | Si | 1 | 2427.98 | 68.00 x 31.00 x 2.50
gauge_ports.stl | Si | Si | 1 | 2733.24 | 60.00 x 25.00 x 2.50
joy_gauge.stl | Si | Si | 1 | 2089.24 | 36.00 x 46.00 x 2.00
joy_shim.stl | Si | Si | 1 | 24.05 | 6.00 x 6.00 x 1.00
joy_spacer.stl | Si | Si | 1 | 109.17 | 5.80 x 5.80 x 5.00
knob.stl | Si | Si | 1 | 3027.13 | 20.00 x 20.00 x 11.00
pcb_clip.stl | Si | Si | 1 | 77.93 | 8.10 x 5.60 x 2.10
spacer.stl | Si | Si | 1 | 845.09 | 8.20 x 8.20 x 19.50
spacer_long.stl | Si | Si | 1 | 953.44 | 8.20 x 8.20 x 22.00
spacer_short.stl | Si | Si | 1 | 736.75 | 8.20 x 8.20 x 17.00

Fitcheck CSG sin volumen antes de la junta: objeto vacio (ver fitcheck.log).
Componentes electronicos: envelopes nominales; sin prueba fisica.


## Revisión V4.1 — alojamiento de batería LiPo externa (5 de diciembre de 2026)

Cambios en `RC_JoyC_V4.scad`: se sustituye la bandeja auxiliar 18 × 14 por un alojamiento de batería bajo la palanca izquierda (interior 34,2 × 53,2 mm, nervios de 4 mm, pared exterior como cuarto lado). Se añaden dos postes de brida (piloto Ø1,65) y la pieza `bat_strap`, y se desplaza la guía de cable de (−22, 3) a (−15, −8). Se regeneraron `base.stl` y `bat_strap.stl` con OpenSCAD.

Intersecciones CSG comprobadas (vacías = sin interferencia), con una celda de la envolvente máxima de 33 × 52 × 12 mm sobre 1 mm de espuma:

| Comprobación | Resultado |
|---|---|
| Batería ∩ base | Vacía |
| Batería ∩ JoyC, cargador, ESP32, OLED, encoder, interruptor (maquetas) | Vacía |
| Batería ∩ frontal | Vacía |
| Brida ∩ maquetas / frontal / batería | Vacía |
| Junta base ∩ frontal (fitcheck original) | Vacía |
| Base ∩ maquetas | Mismo contacto de apoyo que la V4.0 original (geometría idéntica), sin cambios |

Holgura entre la brida (cara superior z = 18,7) y la cara inferior del PCB del JoyC (z = 23): 4,3 mm. Hay que comprobar con calibre los pines pasantes de los joysticks bajo el PCB. Las maquetas son aproximaciones, no modelos del fabricante.


## Revisión V4.2 — batería 603450 e interruptor MTS-202 (8 de diciembre de 2026)

- Alojamiento ampliado a 36,2 × 53,2 mm interior para la 603450 (52 × 35 × 6). Espesor máximo admitido 7 mm. Postes de brida en x = −61 (integrado en la pared) y x = −19,2; brida a z = 11,3–13,7. Ranura de 14 mm en el nervio inferior para los cables.
- La 603050 de 1000 mAh ofrecida (60 × 33 × 6) **no cabe a lo largo**: el poste de cierre de la esquina (−55, 37) limita el alojamiento a 53 mm.
- Hueco rectangular del interruptor sustituido por un taladro Ø6,4; maqueta del cuerpo 11,6 × 10,2 × 12,8 mm más pines de 4 mm. `gauge_ports` actualizado.
- Guía de cable desplazada a (−13, −16).

| Comprobación (intersección CSG) | Resultado |
|---|---|
| Batería ∩ base / maquetas / frontal | Vacía |
| Brida ∩ maquetas / frontal / batería | Vacía |
| Interruptor ∩ batería / frontal | Vacía |
| Interruptor ∩ base | 0 caras: solo apoyo contra la cara interior de la pared |
| Junta base ∩ frontal | Vacía |

Regenerados `base.stl`, `bat_strap.stl` y `gauge_ports.stl`.


## Revisión V4.3 — reducción de piezas (8 de diciembre de 2026)

- `gate_deck`: los dos limitadores, cuatro columnas de 19,5 mm con insertos M3 y un puente inferior forman una sola pieza. Sustituye a `gate_*` (4 variantes) y `spacer*` (3 variantes).
- `center_cover`: lleva integrados los cuatro separadores de 5 mm. Se elimina `joy_spacer`.
- Encoder sujeto con su tuerca: se eliminan `encoder_bar` y los cuatro postes del frontal. Maqueta del encoder con el cuerpo apoyado en la cara interior del frontal.
- Piezas de montaje: de 21 a 10.

| Comprobación (intersección CSG) | Resultado |
|---|---|
| Limitadores ∩ JoyC, placas, OLED, encoder, interruptor | Vacía |
| Limitadores ∩ ruleta / tapa central / antena | Vacía |
| Limitadores ∩ frontal | Solo contacto plano (pie de las columnas sobre la cara) |
| Encoder ∩ frontal | Solo contacto plano (cuerpo contra la cara interior) |
| Tapa central ∩ JoyC | Solo contacto plano (separadores sobre el PCB) |
| Junta base ∩ frontal | Vacía |

Regenerados `front.stl`, `gate_deck.stl` y `center_cover.stl`, y las vistas de conjunto, despiece, interior y frontal.


## Revisión V4.4 — tapa superior cerrada (8 de diciembre de 2026)

- `front.stl` pasa a ser una tapa cerrada tipo caja (estilo Nikko): paredes de 2,5 mm desde la junta (z = 28,2) hasta z = 55,5, chaflán superior de 3 mm, piel de 2,8 mm.
- Las ranuras limitadoras (19 × 39, chaflanes) están en la propia tapa, con un engrosamiento interior a 5 mm alrededor de cada ranura: misma geometría y altura que el `gate_deck` V4.3. Se eliminan `gate_deck`, `center_cover` y sus tornillos.
- OLED y encoder suben a la cara interior de la tapa (`oled_post_z`, `enc_clip_z` derivados de `top_z`). Rebaje en los postes del OLED para no tocar el cristal (la maqueta V4.3 lo tocaba).
- Columnas de la carcasa hasta la piel, insertos M3 al pie (sin cambio en la base ni en los M3×25).
- Corregido fallo heredado de V4.2: el extremo izquierdo de la brida de batería quedaba dentro de la pared de la base (y sobresalía 1,5 mm por fuera). Ahora es una lengüeta bajo un gancho moldeado en la pared, con un solo M2 en el poste derecho.
- Piezas de montaje: de 10 a 8.

| Comprobación (intersección CSG) | Resultado |
|---|---|
| Tapa ∩ JoyC, placas, encoder, interruptor, batería, antena (maquetas) | Vacía |
| Tapa ∩ OLED | Solo contacto plano (postes sobre el PCB, z = 49) |
| Tapa ∩ ruleta | Vacía |
| Tapa ∩ palanca izq./der. inclinada ±18° en su eje libre | Vacía |
| Junta base ∩ tapa | Solo contacto plano en z = 28,2 |
| Brida ∩ base | Vacía |

Regenerados `front.stl`, `base.stl`, `bat_strap.stl` y las vistas. Eliminados `gate_deck.stl`, `center_cover.stl` y `vista_gate_deck.png`.

## Revisión V4.5 — caja más baja y palancas (8 de diciembre de 2026)

- JoyC bajado de z = 23 a z = 18: su portapilas queda a 0,1 mm del suelo y el PCB a 4,3 mm sobre la brida de batería. Guía de cable desplazada a (−14,5, −16) para no tocar el portapilas.
- Tapa bajada 8 mm: `top_z = joy_z + 29,5` = 47,5. Caja 126 × 96 × 47,5 (antes 55,5).
- Nuevas palancas `lever.stl` (×2) encajadas sobre los capuchones; la ranura (21,9 × 41,9) actúa sobre su falda Ø19,4, 4,5 mm de solape.
- Pantalla y encoder bajan con la tapa (parámetros derivados).

| Comprobación (intersección CSG) | Resultado |
|---|---|
| Tapa ∩ maquetas (JoyC, placas, encoder, interruptor, batería, antena) | Vacía |
| Tapa ∩ OLED | Solo contacto plano (postes sobre el PCB, z = 41) |
| Tapa ∩ ruleta / palancas en reposo | Vacía |
| Palanca + palo inclinados ±25° en su eje libre (izq. y der.) | Vacía |
| Palanca izq. inclinada 4° en el eje bloqueado | Vacía; a 10° toca la ranura (el tope funciona) |
| JoyC ∩ base | Solo contacto plano (PCB sobre los postes, z = 18) |
| JoyC ∩ batería, cargador, ESP32, interruptor | Vacía |
| Junta base ∩ tapa | Solo contacto plano en z = 28,2 |

Regenerados `front.stl`, `base.stl`, `lever.stl` (nuevo) y las vistas; nueva `vista_lateral.png`. Mallas cerradas, orientación coherente, una componente.

## Revisión V4.6 — palancas finas tipo Nikko (8 de diciembre de 2026)

- Se retira el plástico original de los sticks (cúpula + capuchón). Palanca impresa sobre el eje desnudo: cubo Ø9 × 5, varilla Ø5, bola Ø8.
- Sin la cúpula, la tapa baja a `top_z = joy_z + 26` = 44 mm (antes 47,5). Ranuras estrechas 6,2 × 18 mm en la piel de 2,8 mm.
- `gauge.stl` pasa a ser tres cubos de prueba del alojamiento del eje.
- Supuestos sin medir: eje 3,6 × 2,6 × 4,5 mm, base a joy_z + 16,7, pivote a joy_z + 16,2.

| Comprobación (intersección CSG) | Resultado |
|---|---|
| Tapa ∩ maquetas | Vacía, salvo contacto plano de los postes con el PCB del OLED (z = 37,5) |
| Tapa ∩ ruleta / palancas en reposo | Vacía |
| Palanca ±28° en su eje libre (izq. y der.) | Vacía; a 40° toca el extremo de la ranura |
| Palanca izq. 2,5° en el eje bloqueado | Vacía; a 8° toca la ranura |
| Junta base ∩ tapa | Solo contacto plano en z = 28,2 |

Regenerados `front.stl`, `lever.stl`, `gauge.stl` y las vistas.

## Revisión V4.7 — sin encoder (8 de diciembre de 2026)

- Se elimina el encoder HW-040 y su ruleta: taladro de la tapa, maqueta y `knob.stl`. Los menús se manejan con las palancas (firmware emisor v0.2.0, módulo `nav`), solo con el coche desarmado. Quedan libres los GPIO 6, 7 y 10.
- Tapa ∩ maquetas: vacía, salvo el contacto plano de los postes con el PCB del OLED. Tapa ∩ palancas en reposo: vacía. `front.stl` regenerado (malla cerrada, una componente).

## Revisión V5.0 — versión fina (9 de diciembre de 2026)

- JoyC a z = 6,3 (portapilas desoldado, 3,5 mm bajo el PCB). `joy_y` = −19,5: borde inferior a 0,5 de la pared.
- Batería 603450 tumbada en la franja superior (x = 0, y = 29,3), cargador a la izquierda y ESP32 a la derecha, ambos girados con el USB-C hacia los costados. Interruptor (x = −44, z = 10) y antena (x = 44, z = 10) en el canto superior.
- OLED entre las palancas (y = joy_y). Cuerpo 126 × 102 × 25; cúpulas Ø36 hasta 32,3 con las ranuras; junta a z = 19.
- Columnas de la tapa a ras de su labio; tapa impresa boca arriba. Tornillos M3×18.
- Corregidos los rótulos de los costados, que quedaban como huecos cerrados dentro de la pared.

| Comprobación (intersección CSG) | Resultado |
|---|---|
| Tapa ∩ maquetas | Vacía, salvo contacto plano de los postes con el PCB del OLED (z = 18,5) |
| Base ∩ maquetas (JoyC, batería, placas, interruptor, antena, OLED) | Volumen 0: solo apoyos |
| JoyC ∩ batería, placas, interruptor, antena, OLED | Vacía |
| Batería ∩ placas, interruptor, antena, OLED | Vacía |
| Palancas en reposo / ±28° en su eje libre | Vacía |
| Palanca izq. 2,5° en el eje bloqueado | Vacía; a 8° toca la ranura |
| Junta base ∩ tapa | Solo contacto plano en z = 19 |

Regenerados `base.stl`, `front.stl`, `bat_strap.stl`, `lever.stl` y las vistas (mallas cerradas, una componente).

## Revisión V5.1 — pantalla sobre la batería (9 de diciembre de 2026)

- OLED centrado sobre la batería (y = 29,3) bajo un realce de 34 × 34,5 mm hasta z = 28, con chaflán de 2. PCB del OLED a z = 20, 6,3 mm sobre la brida de batería.
- Ventana con esquinas de radio 2 y canto exterior redondeado de radio 1,6.
- Eliminados los rótulos ESC, SERVO y ESP-NOW de la cara superior.

| Comprobación (intersección CSG) | Resultado |
|---|---|
| Tapa ∩ maquetas | Vacía, salvo contacto plano de los postes con el PCB del OLED (z = 21,5) |
| OLED ∩ batería, brida, JoyC | Vacía |
| Tapa ∩ palancas en reposo | Vacía |
| Junta base ∩ tapa | Solo contacto plano en z = 19 |

Regenerado `front.stl` (malla cerrada, una componente) y las vistas; nueva `vista_pantalla.png`.

## Revisión V5.2 — cantos redondeados (9 de diciembre de 2026)

- Chaflanes sustituidos por radios: tapa R3, cúpulas R2,5 con acuerdo cóncavo R2 en la base, realce de la pantalla R1,5 con acuerdo R2, ranuras R1 en el borde exterior, canto inferior de la base R1,5. Espesor mínimo en los cantos de la tapa ≥ 2,2 mm.

| Comprobación (intersección CSG) | Resultado |
|---|---|
| Tapa ∩ maquetas | Vacía, salvo contacto plano de los postes con el PCB del OLED |
| Tapa ∩ palancas en reposo y a ±28° en su eje libre | Vacía |
| Junta base ∩ tapa | Solo contacto plano en z = 19 |

Regenerados `front.stl` y `base.stl` (mallas cerradas, una componente) y las vistas; nueva `vista_palanca.png`.
