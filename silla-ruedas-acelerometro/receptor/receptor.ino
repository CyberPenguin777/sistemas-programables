#include <SoftwareSerial.h>

SoftwareSerial BT(2, 3); // RX, TX del HM-10

// Pines L9110S
#define A1A 5
#define A1B 6
#define B1A 9
#define B1B 10

char DATOS = '5'; // Detenido al iniciar

void setup() {
  Serial.begin(9600);
  BT.begin(9600);

  pinMode(A1A, OUTPUT);
  pinMode(A1B, OUTPUT);
  pinMode(B1A, OUTPUT);
  pinMode(B1B, OUTPUT);

  // Motores apagados al iniciar
  analogWrite(A1A, 0);
  analogWrite(A1B, 0);
  analogWrite(B1A, 0);
  analogWrite(B1B, 0);
}

void loop() {
  if (BT.available()) {
    DATOS = BT.read();
  }

  // Control motores
  switch (DATOS) {
    case '1': // Adelante
      analogWrite(A1A, 130);
      analogWrite(A1B, 0);
      analogWrite(B1A, 130);
      analogWrite(B1B, 0);
      break;
    case '2': // Atrás
      analogWrite(A1A, 0);
      analogWrite(A1B, 110);
      analogWrite(B1A, 0);
      analogWrite(B1B, 110);
      break;
    case '3': // Izquierda
      analogWrite(A1A, 120);
      analogWrite(A1B, 0);
      analogWrite(B1A, 0);
      analogWrite(B1B, 120);
      break;
    case '4': // Derecha
      analogWrite(A1A, 0);
      analogWrite(A1B, 120);
      analogWrite(B1A, 120);
      analogWrite(B1B, 0);
      break;
    case '5': // Detenido
    default:
      analogWrite(A1A, 0);
      analogWrite(A1B, 0);
      analogWrite(B1A, 0);
      analogWrite(B1B, 0);
      break;
  }

  delay(10);
}
