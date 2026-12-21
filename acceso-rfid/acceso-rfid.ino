#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>


// Pines del RFID
#define RST_PIN 9
#define SS_PIN 10


// Objetos
MFRC522 rfid(SS_PIN, RST_PIN);
Servo servo;


// Pines de salida
int ledVerde = 5;  // LED verde
int buzzer = 7;    // Buzzer
int ledRojo = 8;   // LED rojo


// UID autorizado (se debe agregar el registro de cada tarjeta que se integre al sistema)
byte uidAutorizado[4] = {0x27, 0x31, 0xB4, 0x05};


// Función para verificar si el UID es válido
bool esUIDAutorizado(byte *uid) {
  for (byte i = 0; i < 4; i++) {
    if (uid[i] != uidAutorizado[i]) {
      return false;
    }
  }
  return true;
}


void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();


  servo.attach(3);    // Servo en pin 3
  servo.write(0);     // Puerta cerrada al inicio


  pinMode(ledVerde, OUTPUT);
  pinMode(ledRojo, OUTPUT);
  pinMode(buzzer, OUTPUT);


  digitalWrite(ledVerde, LOW);
  digitalWrite(ledRojo, LOW);
  digitalWrite(buzzer, LOW);


  Serial.println("Sistema listo, acerque su tarjeta...");
}


void loop() {
  // Esperar tarjeta
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }


  // Mostrar UID leído
  Serial.print("UID detectado: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();


  // Comparar UID
  if (esUIDAutorizado(rfid.uid.uidByte)) {
    Serial.println("Acceso permitido");
    accesoPermitido();
  } else {
    Serial.println("Acceso denegado");
    accesoDenegado();
  }


  // Detener comunicación con la tarjeta
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}


// ---- FUNCIONES ----


void accesoPermitido() {
  digitalWrite(ledVerde, HIGH);
  digitalWrite(ledRojo, LOW);


  // Pitido largo
  digitalWrite(buzzer, HIGH);
  delay(500);
  digitalWrite(buzzer, LOW);


  // Abrir puerta
  servo.write(90);
  delay(3000);    // Mantener abierta 3 segundos
  servo.write(0); // Cerrar


  digitalWrite(ledVerde, LOW); // Apagar verde al cerrar
}


void accesoDenegado() {
  digitalWrite(ledRojo, HIGH);
  digitalWrite(ledVerde, LOW);


  // Tres pitidos
  for (int i = 0; i < 3; i++) {
    digitalWrite(buzzer, HIGH);
    delay(300);
    digitalWrite(buzzer, LOW);
    delay(200);
  }


  digitalWrite(ledRojo, LOW);
}
