# Silla de ruedas controlada por acelerómetro

Prototipo a escala enfocado en accesibilidad para personas con movilidad reducida: en lugar de exigir fuerza para empujar manualmente las ruedas o sostener palancas rígidas, basta una ligera inclinación en una sola muñeca para dirigir el avance, la reversa y los giros.

La arquitectura separa la captura del gesto del control de potencia mediante **BLE (Bluetooth Low Energy)**:
- **Pulsera transmisora (`transmisor/transmisor.ino`):** un **Arduino Nano 33 IoT** lee su acelerómetro integrado (`Arduino_LSM6DS3.h`) y envía el comando mediante su radio BLE integrado (`ArduinoBLE.h`) al servicio UART del HM-10 (`FFE0` / `FFE1`).
- **Silla receptora (`receptor/receptor.ino`):** un **Arduino Nano** recibe el carácter a través del módulo **HM-10** (`SoftwareSerial` en pines `2` y `3`) y acciona los motores mediante el puente H **L9110S**.

## Demostración del prototipo

![Silla de ruedas dirigida con una sola muñeca](./assets/demo-preview.jpg)

## Diagrama del circuito

![Diagrama de conexiones de la silla de ruedas](./assets/circuito.jpg)

## Comandos de movimiento

| Carácter | Condición de inclinación | Acción |
| :---: | :--- | :--- |
| `1` | `ay > 0.3` | Avanzar |
| `2` | `ay < -0.3` | Retroceder |
| `3` | `ax > 0.3` | Girar a la izquierda |
| `4` | `ax < -0.3` | Girar a la derecha |
| `5` | Dentro del rango neutral | Detener |

*(Nota: el código del transmisor se corrigió respecto al reporte original, que incluía `ArduinoBLE.h` pero escribía por `SoftwareSerial`. Ahora emplea el radio BLE integrado del Nano 33 IoT para coincidir con el diagrama de conexiones.)*
