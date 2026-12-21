# Acceso por tarjeta RFID

Prototipo pensado para proteger el ingreso a un área restringida sin depender de llaves mecánicas fáciles de extraviar o duplicar. El sistema lee el identificador único (UID) de una tarjeta o llavero RFID: si está autorizado, emite un pitido largo, enciende el LED verde y abre la puerta durante tres segundos; si no coincide, alerta con tres pitidos cortos y el LED rojo.

## Demostración

- **TikTok:** [Ver video](https://www.tiktok.com/@cyber_penguin777/video/7586787123865423111)
- **Instagram:** [Ver publicación](https://www.instagram.com/p/DSlK4mcijzx/)

## Maqueta armada

![Maqueta del sistema de acceso RFID](./assets/maqueta.jpg)

## Diagrama del circuito

![Diagrama de conexiones del acceso RFID](./assets/circuito.png)

## Pines utilizados

| Componente | Pin en Arduino UNO | Función |
| :--- | :---: | :--- |
| MFRC522 (`SS` / `SDA`) | `10` | Selección de esclavo SPI |
| MFRC522 (`RST`) | `9` | Reinicio del lector |
| Servomotor | `3` | Apertura (`90°`) y cierre (`0°`) |
| LED verde | `5` | Indicador de acceso permitido |
| Buzzer | `7` | Alerta sonora |
| LED rojo | `8` | Indicador de acceso denegado |

## Uso en Arduino IDE

1. Instala las bibliotecas `MFRC522` y `Servo` desde el gestor de bibliotecas.
2. Abre `acceso-rfid.ino` y carga el programa en el Arduino UNO.
3. Abre el monitor serial a `9600` baudios para consultar el UID de tus tarjetas y actualizar `uidAutorizado` si deseas registrar nuevas.
