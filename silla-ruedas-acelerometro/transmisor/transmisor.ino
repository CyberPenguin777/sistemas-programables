#include <Arduino_LSM6DS3.h> // Acelerómetro y giroscopio integrados del Nano 33 IoT
#include <ArduinoBLE.h>      // Radio BLE integrado del Nano 33 IoT

// Servicio y característica UART estándar del módulo HM-10
const char* HM10_SERVICE_UUID = "ffe0";
const char* HM10_CHAR_UUID    = "ffe1";

BLEDevice hm10;
BLECharacteristic txChar;
char ultimoCmd = '5';

void setup() {
  Serial.begin(9600);

  if (!IMU.begin()) {
    Serial.println("Error al iniciar el acelerómetro");
    while (1);
  }

  if (!BLE.begin()) {
    Serial.println("Error al iniciar BLE");
    while (1);
  }

  Serial.println("Buscando módulo HM-10 por BLE...");
  BLE.scanForUuid(HM10_SERVICE_UUID);
}

void loop() {
  if (!hm10) {
    BLEDevice encontrado = BLE.available();
    if (encontrado && encontrado.connect()) {
      BLE.stopScan();
      if (encontrado.discoverAttributes()) {
        txChar = encontrado.characteristic(HM10_CHAR_UUID);
        if (txChar) {
          hm10 = encontrado;
          Serial.println("Conectado al HM-10");
        } else {
          encontrado.disconnect();
          BLE.scanForUuid(HM10_SERVICE_UUID);
        }
      } else {
        encontrado.disconnect();
        BLE.scanForUuid(HM10_SERVICE_UUID);
      }
    }
    return;
  }

  if (!hm10.connected()) {
    hm10 = BLEDevice();
    txChar = BLECharacteristic();
    Serial.println("Conexión perdida, buscando HM-10...");
    BLE.scanForUuid(HM10_SERVICE_UUID);
    return;
  }

  float ax, ay, az;
  if (IMU.accelerationAvailable()) {
    IMU.readAcceleration(ax, ay, az);
    char cmd = '5'; // Detenido por defecto

    // Reglas de inclinación (ajustables según la orientación de la pulsera)
    if (ay > 0.3)       cmd = '1'; // Adelante
    else if (ay < -0.3) cmd = '2'; // Atrás
    else if (ax > 0.3)  cmd = '3'; // Izquierda
    else if (ax < -0.3) cmd = '4'; // Derecha

    if (cmd != ultimoCmd) {
      txChar.writeValue((uint8_t)cmd);
      ultimoCmd = cmd;
    }
  }

  delay(100);
}
