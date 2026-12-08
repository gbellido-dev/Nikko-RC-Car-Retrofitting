# Mando RC JoyC V4.0 - prototipo mecanico

Dimensiones del cuerpo (V4.6): 126 x 96 x 44 mm con la tapa cerrada. No incluyen antena, palancas (+18 mm) ni ruleta. Coordenadas de montaje: X izquierda/derecha, Y+ canto superior, Z+ frontal. El JoyC queda completamente cubierto por la tapa; solo asoman los capuchones por las ranuras. Los componentes de las vistas son aproximaciones dimensionales, no modelos CAD oficiales. No se ha realizado un montaje fisico.

## Piezas a imprimir (STL, mm)

| Archivo | Cantidad | Notas |
|---|---:|---|
| base.stl | 1 | Fondo, paredes, cuatro postes JoyC, soportes USB, alojamiento de bateria LiPo (V4.1), cableado |
| bat_strap.stl | 1 | Brida de bateria (V4.4): lengueta bajo el gancho de la pared izquierda + un tornillo M2 autorroscante |
| front.stl | 1 | V4.4: tapa superior cerrada con ranuras limitadoras integradas (izq. vertical, der. horizontal), ventana OLED, taladro encoder, labio y 4 columnas con insertos M3. Ya orientada cara exterior abajo, sin soportes |
| joy_shim.stl | segun ajuste | Arandela de 1 mm, para adaptar apoyo JoyC; no apilar sin revisar la altura del cubo de la palanca bajo la tapa |
| pcb_clip.stl | 4 | Dos clips por placa USB; girar lengueta hacia borde de PCB. Evitar soldaduras |
| knob.stl | 1 | Ruleta para eje D nominal 6 mm; ajuste provisional |
| lever.stl | 2 | V4.6: palanca fina (varilla 5 mm, bola 8 mm) sobre el eje desnudo del joystick, tras quitar el plastico original. De pie, cubo en la cama |
| gauge.stl | 1 | Tres cubos de prueba del alojamiento del eje: -0.2 / nominal / +0.2 mm (1, 2, 3 puntos) |
| gauge_ports.stl | 1 | Galga interruptor, antena y USB-C |
| joy_gauge.stl | 1 | Galga de separacion 28 x 38 mm, medir antes de fabricar base |

## Montaje y comprobaciones

1. Imprimir primero las galgas. Verificar los cuatro agujeros JoyC. Quitar el plastico de cada stick (cupula + capuchon) y medir el eje desnudo: seccion, altura y altura de su base sobre el PCB; ajustar stem_hole, stem_depth, stem_z y elegir ajuste con gauge.stl antes de imprimir las palancas. La ranura de la tapa (6.2 x 18 mm) actua sobre la varilla de 5 mm: +/-4 grados en el eje bloqueado. Probar sin forzar, la palanca debe volver al centro sin atascarse; comprobar pulsacion central. Adaptar slot_play, slot_travel, top_z en OpenSCAD. No se ha medido el recorrido real del JoyC. No conducir si se atasca o limita indebidamente el retorno.
2. Bateria (V4.2): LiPo 603450 1200 mAh (52 x 35 x 6 mm) con PCM, bajo la palanca izquierda con el extremo de los cables hacia el cargador (Y-), saliendo por la ranura de 14 mm del nervio. Espuma adhesiva de 1 mm en el fondo y 1 mm encima; brida impresa: meter la lengueta bajo el gancho de la pared izquierda y atornillar el otro extremo con un M2. Retirar la celda original del JoyC.
2b. Colocar cargador a la izquierda y ESP32 a la derecha (visto desde el frontal), USB hacia Y-. Verificar offset lateral real del USB del cargador: estimado +5.5 mm; los puertos de la pared son 13.8 x 8 mm para conector y cable. Reposicionar si no se alinea. Ajustar con pequenas arandelas de apoyo si cambia altura de conector. No sujetar las PCB sobre componentes ni almohadillas de soldadura; emplear clips aislantes.
3. Montar JoyC en cuatro postes a z=18 mm (V4.5; el portapilas del JoyC queda a 0.1 mm del suelo) con tornillos M2 provisionales (piloto 1.65). La posicion de agujeros se ha tomado del plano: x +/-14, y relativo +23.5/-14.5. Diametro de agujero real y superficie de apoyo pendientes. Sin su celda original. No forzar los tornillos; si los agujeros no coinciden, ajustar parametros. Bateria accesible desmontando tapa/JoyC.
4. Fijar OLED desde dentro de la tapa con cuatro M2 (PCB 27.5 x 27.8, paso 23.5 x 23.8, agujeros nominales 2 mm). Ventana 24.2 x 13.3 desplazada 2.098 mm hacia arriba respecto al centro PCB. Ajustar longitud de los tornillos para no atravesar el frontal ni tocar cristal. Los postes llevan un rebaje para no apoyar en el cristal.
5. Encoder HW-040: pasar el casquillo roscado por el taladro de 7.6 mm desde dentro y apretar con la tuerca y arandela que trae; el cuerpo queda apoyado en la cara interior de la tapa y la PCB colgando detras. Comprobar que la ruleta no impide pulsar.
6. Montar antena en orificio 6.6 mm (pared reforzada ~3.6), tuerca exterior/interior segun conector. Probar longitud de rosca. Interruptor de palanca MTS-202 en taladro 6.4 mm (V4.2), tuerca por fuera; verificar con gauge_ports. Apertura auxiliar 7 x 3 junto a CHARGE para observar LED mediante guia de luz opcional; posicion LED sin verificar. No hay guia de luz incluida.
7. Tapa: insertar cuatro casquillos M3 al pie de sus columnas, de laton de diametro compatible con piloto 4.2 mm y longitud max. 5.2 mm (verificar fabricante). Tornillos M3x25 aproximados desde fondo, cabeza max 6.6 mm, comprobar longitud antes de apretar. Al cerrar, guiar los capuchones por las ranuras. Comprobar retorno, pulsacion y recorrido. Clips y brida de bateria: tornillos M2 cortos, medir profundidad disponible.
8. Impresion: PETG, capa 0.2 mm, 4 perimetros, 25-35% relleno, 5 capas superiores/inferiores. Base con fondo plano sobre cama; tapa ya con cara exterior hacia abajo (chaflan superior imprimible sin soportes). Las aperturas laterales horizontales pueden necesitar soporte local desde la cama o soporte manual (especialmente hueco interruptor); retirar antes de insertar placas. Galgas y bridas imprimen planas. No usar soportes dentro de pilotos si es posible.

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
