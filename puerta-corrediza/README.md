# Puerta corrediza automática

El sensor ultrasónico detecta objetos a 20 cm o menos y activa el motor de la puerta. Cuando se despeja la entrada, la maqueta espera unos segundos antes de cerrarse.

## Demostración y recursos

- **TikTok:** [Ver video](https://www.tiktok.com/@cyber_penguin777/video/7586787123865423111)
- **Instagram:** [Ver publicación](https://www.instagram.com/p/DSlK4mcijzx/)
- **Presentación:** [Ver en Canva](https://canva.link/ram3hwwtc1uq1es)
- **Simulación:** [Ver circuito en Tinkercad](https://www.tinkercad.com/things/fUSa6HQc7bc-puerta-automatica-sensor-ultrasonico)

## Maqueta armada

![Maqueta de la puerta corrediza automática](./assets/maqueta.png)

## Diagrama del circuito

![Diagrama del circuito de la puerta corrediza](./assets/circuito.png)

## Pines utilizados

| Componente | Pin en Arduino UNO | Función |
| :--- | :---: | :--- |
| Sensor ultrasónico `HC-SR04` (`TRIG`) | `10` | Disparo de pulso |
| Sensor ultrasónico `HC-SR04` (`ECHO`) | `9` | Lectura de eco |
| Controlador L293D (`ENA`) | `3` | Control de velocidad PWM |
| Controlador L293D (`IN1`) | `6` | Sentido de apertura |
| Controlador L293D (`IN2`) | `5` | Sentido de cierre |

## Uso en Arduino IDE

Abre `puerta-corrediza.ino`, selecciona **Arduino UNO** y carga el programa. No requiere bibliotecas externas.
