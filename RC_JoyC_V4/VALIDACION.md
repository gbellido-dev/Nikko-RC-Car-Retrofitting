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
