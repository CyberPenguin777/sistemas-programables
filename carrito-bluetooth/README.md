# Carrito robótico (evasión de obstáculos y Bluetooth)

Plataforma móvil de dos ruedas motorizadas diseñada para aprender navegación robótica con hardware accesible. El chasis admite dos formas de operación con el mismo par de motores:

- **`evasion-obstaculos/evasion-obstaculos.ino`:** código base para que el carrito esquive objetos de manera autónoma usando el sensor ultrasónico **HC-SR04** (coincide con el diagrama de conexiones y el modelo 3D).
- **`control-bluetooth/control-bluetooth.ino`:** adaptación para dirigirlo manualmente desde el teléfono mediante un módulo Bluetooth **HC-06** a `9600` baudios.

## Modelo 3D

- **Tinkercad:** [Ver diseño AutoRobotPedro](https://www.tinkercad.com/things/bSJmznOy8Rp-autorobotpedro?sharecode=LGUnpy9itf53WuUziUHrl2sl22PMamcteqZuYqEZFw4)

<p align="center">
  <img src="./assets/modelo-3d.png" alt="Vista previa del modelo 3D AutoRobotPedro" width="420">
</p>

## Fotografía del prototipo

<p align="center">
  <img src="./assets/carrito-frente.jpg" alt="Carrito robótico vista frontal" width="360">
</p>

## Diagrama del circuito

![Diagrama de conexiones del carrito](./assets/circuito.png)

## Pines y comandos

| Componente | Pines en Arduino Nano |
| :--- | :---: |
| Motor 1 (`L9110`) | `5`, `6` |
| Motor 2 (`L9110`) | `9`, `10` |
| Sensor `HC-SR04` (`Trig` / `Echo`, modo autónomo) | `A4`, `A5` |

### Comandos en modo Bluetooth (`control-bluetooth.ino`)

| Carácter recibido | Acción |
| :---: | :--- |
| `F` | Avanzar |
| `B` | Retroceder |
| `L` | Girar a la izquierda |
| `R` | Girar a la derecha |
| `S` | Detener |
