# Firmware RC JoyC V4

| Carpeta | Contenido | Estado |
|---|---|---|
| [`emisor/`](emisor) | Mando: JoyC + OLED + ESP32-C3 SuperMini (sin encoder: los menús se manejan con las palancas) | v0.2.0, escrito; **sin compilar para el ESP32 ni probar en hardware** |
| [`common/rc_protocol.h`](common/rc_protocol.h) | Tramas ESP-NOW compartidas TX/RX | v1 |
| `receptor/` | Coche: ESP32-C3 + ESC KYRC 40A + servo D1090PL | Pendiente |

El código se ha comprobado solo con una compilación de sintaxis en PC contra cabeceras simuladas (rutas de Arduino-ESP32 2.x y 3.x), sin advertencias con `-Wall -Wextra`. La primera compilación real con PlatformIO puede exigir pequeños ajustes de API.

## Compilar y cargar el emisor

1. Instalar VS Code + extensión PlatformIO (o `pip install platformio`).
2. Abrir la carpeta `firmware/emisor` y ejecutar **Build**, o en terminal:

```bash
cd firmware/emisor
pio run -t upload      # USB-C PROG del SuperMini
pio device monitor     # 115200 baudios
```

Si la placa no entra en modo carga: mantener BOOT, pulsar RESET, soltar BOOT. Durante la programación, desconectar la salida del elevador LX-LCBST (README del mando §4).

## Conexiones del emisor

Provisionales, en `emisor/src/config.h` (README del mando §5):

| Señal | GPIO SuperMini | Notas |
|---|---|---|
| I2C SDA / SCL (JoyC + OLED) | 4 / 5 | Bus compartido a 400 kHz, niveles de 3,3 V |
| GPIO 6 / 7 / 10 | libres | Antes encoder (eliminado en v0.2.0) |
| Batería del mando | 0 (ADC) | Divisor 100 kΩ / 47 kΩ desde B+; sin divisor la pantalla muestra «TX sin medida» |

## Puesta en marcha en banco (en este orden)

1. **Sin coche.** Cargar el firmware con solo JoyC y OLED conectados. Hasta calibrar, la navegación usa los valores por defecto: si no responde bien, entrar al monitor con el pulsador derecho y calibrar primero.
2. **Menú → JoyC → Monitor I2C.** Mover cada palanca por separado y comprobar:
   - que la izquierda arriba/abajo mueve `61` y la derecha izquierda/derecha mueve `62`. Si no, cambiar `IDX_THROTTLE` / `IDX_STEER` en `config.h`;
   - que el pulsador izquierdo enciende `b4` y el derecho `b0`. Si no, cambiar `BTN_MASK_LEFT` / `BTN_MASK_RIGHT`.
3. Si en las listas la palanca izquierda hacia arriba baja el cursor, cambiar `NAV_INVERT_Y`. Umbral y repetición: `NAV_*` en `config.h`.
4. **JoyC → Calibrar palancas.** Mover ambas palancas a todos los extremos, apretar la palanca derecha, soltarlas y apretarla otra vez.
5. **Batería → Ajuste ADC TX.** Con multímetro en B+, ajustar hasta que la tensión mostrada coincida.
6. El enlace se probará cuando exista el receptor: sin él, la pantalla muestra «SIN VINCULAR» y no es posible armar. Esto es lo esperado.

## Uso

| Acción | Control |
|---|---|
| Acelerador / marcha atrás | Palanca izquierda, eje vertical |
| Dirección | Palanca derecha, eje horizontal |
| Armar | Mantener pulsador izquierdo 2 s en la pantalla de inicio, con enlace y acelerador en neutro; el receptor debe confirmar |
| Desarmar | Pulsador derecho, inmediato, desde cualquier pantalla |
| Menú | Apretar la palanca derecha (pulsación corta), solo desarmado |
| Moverse por las listas | Palanca izquierda abajo/arriba, o derecha a derecha/izquierda |
| Cambiar un valor | Palanca derecha a derecha/izquierda, o izquierda arriba/abajo. Mantener: repite; a fondo: repite rápido |
| Aceptar / guardar | Apretar la palanca derecha (corta) |
| Atrás / cancelar | Mantener apretada la palanca derecha 0,6 s |

Los menús solo responden **desarmado**: armado, las palancas solo conducen. La pulsación derecha que desarma no abre el menú al soltarla.

**Emparejar un coche:** con el coche apagado, en el mando ir a Menú → Emparejar → Buscar receptores. Después encender el coche: durante sus 3 primeros segundos aparece en la lista. Elegirlo y apretar la palanca derecha. El receptor queda guardado en el perfil activo; cada perfil puede tener un coche distinto.

Indicador RGB del JoyC: apagado sin enlace · azul intermitente buscando · azul fijo enlazado y desarmado · amarillo intermitente armando · verde armado · rojo intermitente enlace perdido o failsafe.

Pantalla de inicio (amarillo: perfil y estado; azul: datos):

```text
COCHE 1     DESARMADO
TX 3.92V  68%
RX 7.84V  70%
-54dBm  100Hz
ESC 1500 DIR 1500
```

### Menús

| Menú | Opciones |
|---|---|
| Vehículo | Seleccionar perfil (4), Renombrar, Restablecer ajustes |
| Emparejar | Buscar receptores, Desvincular, Estadísticas |
| Dirección | Trim, Centro, Límite izq./der., Invertir, Expo, Vel. giro |
| Motor | Potencia adelante/atrás, Invertir, Neutro, Rampa acel./freno, Zona muerta |
| JoyC | Calibrar palancas, Zona muerta dir., Monitor I2C |
| Batería | Química RX (NiMH/LiPo), Celdas RX, Ajuste ADC TX |
| Sistema | Contraste, Brillo RGB, Apagar pantalla, Versión, Restaurar fábrica |

Los valores se aplican en vivo mientras se editan y se guardan en NVS solo al confirmar. Los perfiles vienen preparados para el prototipo: 6 × NiMH, potencia adelante 100 %, atrás 50 %.

## Diseño

- Bucle cooperativo de 100 Hz: leer JoyC → máquina de estados → mezcla → envío ESP-NOW → RGB. El OLED se dibuja en RAM a 10 fps y se envía por franjas de 8 px (~3 ms) entre ciclos, de modo que la pantalla nunca retrasa el control.
- El mando calcula los pulsos finales (µs) para ESC y servo con trim, límites, expo, rampas e inversión. Así el receptor queda simple y cambiar de coche es cambiar de perfil.
- Arranca siempre desarmado. El armado necesita confirmación de aplicación del receptor (`TLM_ARMED`), no solo el ACK de radio. Tras failsafe no se rearma solo.
- Entrada inválida (3 lecturas I2C fallidas o valores fuera de 0–200) o enlace perdido estando armado → FAILSAFE. Batería del mando crítica → desarma.

| Módulo | Función |
|---|---|
| `config.h` | Pines, registros, tiempos |
| `storage` | Perfiles y sistema en NVS |
| `joyc` | Lectura I2C y RGB del JoyC |
| `nav` | Navegación de menús con las palancas y el pulsador derecho (solo desarmado) |
| `battery` | ADC y curvas orientativas Li-ion / NiMH |
| `radio` | ESP-NOW, cola de recepción, RSSI |
| `rclink` | Sesión, control, telemetría, búsqueda y vinculación |
| `control` | Normalización, mezcla, estados, RGB |
| `ui` | Pantallas y menús |

## Contrato que deberá cumplir el receptor

Definido en `common/rc_protocol.h` (canal Wi-Fi 1, versión 1):

1. **Emparejamiento:** ventana de **3 s tras cada arranque**, tenga o no mandos guardados. Solo durante esa ventana responde a `DISCOVER` con `ANNOUNCE` (nombre) y a `BIND_REQ` con `BIND_ACK` devolviendo la `session` recibida. Fuera de ella ignora `DISCOVER` y `BIND_REQ`. El funcionamiento normal con mandos ya guardados no espera a que termine la ventana.
2. **Varios mandos:** guarda una lista de hasta 4 MAC de mando en NVS. Volver a vincular un mando ya guardado no lo duplica; con la lista llena se sustituye el más antiguo. `UNBIND` borra solo el mando que lo envía.
3. **Un solo mando al volante:** el coche obedece a un único mando a la vez, el *propietario*. Lo es el primer mando guardado que envíe `CONTROL` válido con el coche desarmado. Los `CONTROL` de otros mandos se ignoran y no reciben telemetría, por lo que en su pantalla aparece «SIN ENLACE». El propietario se libera solo cuando el coche está desarmado y lleva 1 s sin recibir su `CONTROL` (por ejemplo, al apagarlo). Nunca se cambia de propietario estando armado.
4. **Control:** validar CRC, versión y MAC. Si cambia la `session` del propietario, desarmar.
5. **Armado:** armar solo en el flanco 0→1 de `CTRL_WANT_ARMED` con `esc_us` igual al neutro. Desarmar en cuanto el bit valga 0.
6. **Salidas:** desarmado → ESC = `fs_esc_us`; servo puede seguir `servo_us` (permite ajustar el trim). Armado → ESC = `esc_us`. Limitar siempre a 1000–2000 µs.
7. **Failsafe propio:** sin `CONTROL` válido durante 200 ms → desarmar, ESC = `fs_esc_us`, servo = `fs_servo_us`, marcar `TLM_FAILSAFE`. No rearmar al volver la señal.
8. **Telemetría:** enviar solo al propietario, `TELEMETRY` a ≥ 20 Hz con la `session` actual, `TLM_ARMED` real, batería y RSSI. El mando considera perdido el enlace a los 300 ms sin telemetría.

## Pendiente

- [ ] Primera compilación real en PlatformIO y prueba en banco.
- [ ] Firmware del receptor.
- [ ] Cifrado ESP-NOW por receptor (LMK) y canal configurable desde el menú (ahora fijo en 1).
- [ ] Asistente de calibración del ESC (depende del manual del KYRC).
- [ ] Medir latencia, pérdida de paquetes, alcance y consumo.
