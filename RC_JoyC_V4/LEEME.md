# Mando RC JoyC V4.0 - prototipo mecanico

Dimensiones del cuerpo: 126 x 96 x 31 mm. No incluyen antena, palancas, guias ni ruleta. Coordenadas de montaje: X izquierda/derecha, Y+ canto superior, Z+ frontal. El JoyC original completo se monta con sus palancas y LED expuestos. Los componentes de las vistas son aproximaciones dimensionales, no modelos CAD oficiales. No se ha realizado un montaje fisico.

## Piezas a imprimir (STL, mm)

| Archivo | Cantidad | Notas |
|---|---:|---|
| base.stl | 1 | Fondo, paredes, cuatro postes JoyC, soportes USB, alojamiento de bateria LiPo (V4.1), cableado |
| bat_strap.stl | 1 | Brida de bateria; dos tornillos M2 autorroscantes en los postes del alojamiento |
| front.stl | 1 | Frontal, ventana OLED, fijaciones encoder, labio de cierre. Ya orientado cara exterior abajo |
| gate_vertical.stl | 1 | Izquierda, acelerador; ranura nominal 19 x 39 |
| gate_horizontal.stl | 1 | Derecha, direccion; ranura nominal 19 x 39 |
| gate_vertical_wide.stl / gate_horizontal_wide.stl | opcional | Alternativas de 20.5 mm de ancho, no imprimir ademas de las normales si no hace falta |
| spacer.stl | 4 | Separador guia 19.5 mm; probar antes |
| spacer_short.stl / spacer_long.stl | opcional | 17 / 22 mm, alternativas para ajustar altura |
| center_cover.stl | 1 opcional | Tapa central con escotaduras para conector y switch original |
| joy_spacer.stl | 4 opcionales | Separadores 5 mm bajo tapa central; comprobar altura de componentes |
| joy_shim.stl | segun ajuste | Arandela de 1 mm, para adaptar apoyo JoyC; no apilar sin revisar altura de guias |
| pcb_clip.stl | 4 | Dos clips por placa USB; girar lengueta hacia borde de PCB. Evitar soldaduras |
| encoder_bar.stl | 2 | Bridas de apoyo del encoder si no se puede fijar con tuerca. Ajustar altura con arandela/espuma firme |
| knob.stl | 1 | Ruleta para eje D nominal 6 mm; ajuste provisional |
| gauge.stl | 1 | Galga para estimar diametro de capuchon, 17.5, 19, 20.5 mm |
| gauge_ports.stl | 1 | Galga interruptor, antena y USB-C |
| joy_gauge.stl | 1 | Galga de separacion 28 x 38 mm, medir antes de fabricar base |

## Montaje y comprobaciones

1. Imprimir primero las galgas. Verificar los cuatro agujeros JoyC, capuchon, altura disponible, recorrido permitido y pulsacion central. Probar sin forzar; el capuchon debe volver al centro sin atascarse. La guia actua sobre el capuchon, no sobre el eje; es desmontable. Elegir ancho/altura o adaptar gate_width, gate_length, spacer_h en OpenSCAD. El recorrido teorico de la guia de 39 mm con capuchon de 16.5 mm es +/-11.25 mm, no se ha medido el recorrido real del JoyC. No conducir si se atasca o limita indebidamente el retorno.
2. Bateria (V4.2): LiPo 603450 1200 mAh (52 x 35 x 6 mm) con PCM, bajo la palanca izquierda con el extremo de los cables hacia el cargador (Y-), saliendo por la ranura de 14 mm del nervio. Espuma adhesiva de 1 mm en el fondo y 1 mm encima; brida impresa con dos M2. Retirar la celda original del JoyC.
2b. Colocar cargador a la izquierda y ESP32 a la derecha (visto desde el frontal), USB hacia Y-. Verificar offset lateral real del USB del cargador: estimado +5.5 mm; los puertos de la pared son 13.8 x 8 mm para conector y cable. Reposicionar si no se alinea. Ajustar con pequenas arandelas de apoyo si cambia altura de conector. No sujetar las PCB sobre componentes ni almohadillas de soldadura; emplear clips aislantes.
3. Montar JoyC en cuatro postes a z=23 mm con tornillos M2 provisionales (piloto 1.65). La posicion de agujeros se ha tomado del plano: x +/-14, y relativo +23.5/-14.5. Diametro de agujero real y superficie de apoyo pendientes. El hueco central deja la bateria en su portabateria original. La tapa central opcional se fija con los mismos cuatro tornillos y cuatro separadores de 5 mm, solo si no presiona conector, interruptor, soldaduras o PCB. La tapa no sella completamente el conector. No forzar los tornillos; si los agujeros no coinciden, ajustar parametros. Bateria accesible desmontando frontal/JoyC.
4. Fijar OLED desde dentro con cuatro M2 (PCB 27.5 x 27.8, paso 23.5 x 23.8, agujeros nominales 2 mm). Ventana 24.2 x 13.3 desplazada 2.098 mm hacia arriba respecto al centro PCB. Ajustar longitud de los tornillos para no atravesar el frontal ni tocar cristal. Usar apoyo sobre PCB, no panel de vidrio.
5. Encoder HW-040: PCB 24 x 20, hueco 7.6 mm provisional. Usar arandela/tuerca si existe rosca y, si hace falta, bridas posteriores. Altura de PCB y eje no confirmada. La ruleta tiene hueco D provisional; comprobar que no impide pulsar.
6. Montar antena en orificio 6.6 mm (pared reforzada ~3.6), tuerca exterior/interior segun conector. Probar longitud de rosca. Interruptor de palanca MTS-202 en taladro 6.4 mm (V4.2), tuerca por fuera; verificar con gauge_ports. Apertura auxiliar 7 x 3 junto a CHARGE para observar LED mediante guia de luz opcional; posicion LED sin verificar. No hay guia de luz incluida.
7. Frontal: insertar cuatro casquillos M3 de laton de diametro compatible con piloto 4.2 mm y longitud max. 5.2 mm (verificar fabricante). Tornillos M3x25 aproximados desde fondo, cabeza max 6.6 mm, comprobar longitud antes de apretar. Cuatro tornillos M3x30 o M3x35 aprox. y tuercas/ arandelas para guias, segun separador y longitud real. Las guias se montan por fuera; atornillar suavemente y comprobar retorno, pulsacion y recorrido. Las tuercas van debajo del frontal antes de cerrarlo. Clips y bridas: tornillos M2 cortos, medir profundidad disponible.
8. Impresion: PETG, capa 0.2 mm, 4 perimetros, 25-35% relleno, 5 capas superiores/inferiores. Base con fondo plano sobre cama; frontal ya con cara exterior hacia abajo. Las aperturas laterales horizontales pueden necesitar soporte local desde la cama o soporte manual (especialmente hueco interruptor); retirar antes de insertar placas. Las guias, tapa, galgas y bridas imprimen planas. No usar soportes dentro de pilotos si es posible.

## Seguridad electrica (no es un esquema validado)

- Una sola bateria y un solo cargador activo. Confirmar proteccion de la celda original, corriente de carga admisible y pinout del JoyC. No puentear T sin documentacion. Ajustar salida LX-LCBST a 5 V con multimetro antes de conectar, verificar bajo carga. No alimentar el ESP por USB de firmware y elevador simultaneamente sin aislamiento. Interruptor en salida regulada, mando apagado al programar/cargar hasta verificar topologia de alimentacion. El interruptor original del JoyC puede necesitar adaptacion para que el apagado sea efectivo; no se ha verificado su circuito.
- Interruptor general de doble polo en la salida VO+ del LX-LCBST (polo 1: 5 V a ESP32 y JoyC; polo 2: B+ al divisor). La bateria queda siempre conectada al cargador. Divisor 100k/47k en el cableado con termorretractil (la bandeja auxiliar 18 x 14 se ha eliminado en V4.1). Aislar contra cortocircuitos y evitar descarga/inyeccion al GPIO con equipo apagado. Carga con mando apagado si no hay power path. LED RGB solo pairing/armado; bateria en OLED. No se incluye firmware.

## Validacion digital

Los STL de produccion y pruebas se comprobaron con trimesh: malla cerrada, orientacion coherente, volumen positivo, una sola componente conexa por archivo. El ensayo CSG de las mitades, recortado 0.02 mm antes del plano de cierre para ignorar el contacto intencionado, dio objeto vacio tras mover refuerzo de antena. El cierre tiene holgura nominal 0.35 mm por lado. Esto no demuestra ajuste fisico de componentes no medidos, ausencia de interferencias durante movimiento real, resistencia de tornillos ni correcta gestion electrica.

## Fuentes de medidas

- Plano JoyC aportado y documentacion M5Stack U079: https://docs.m5stack.com/en/hat/Hat_JoyC
- Plano OLED 0.96 aportado (27.5 x 27.8, V/A 23.744 x 12.864, agujeros 2 mm).
- ESP32-C3 SuperMini: 22.52 x 18 mm aportado; orientacion USB y espesor estimados.
- Fotos HW-040: PCB 24 x 20 mm. Eje y espesor provisionales.
- LX-LCBST: PCB comercial 23.5 x 19 mm, sin calibre; offset USB, rebajes y altura provisionales.
- Interruptor, conector antena, diametro real de capuchones JoyC, carrera y altura de guia: sin medidas fisicas. Se proporcionan galgas y alternativas.

El archivo RC_JoyC_V4.scad permite cambiar estas cotas y exportar cada pieza mediante `part` (ejemplo: openscad -o base.stl -D 'part="base"' RC_JoyC_V4.scad). Las piezas STL son la geometria generada, las vistas muestran la misma carcasa con componentes esquematicos.
