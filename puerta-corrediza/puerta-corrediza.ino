// Pines del sensor ultrasónico
#define TRIG 10
#define ECHO 9

// Pines del controlador de motor
#define ENA 3
#define IN1 6
#define IN2 5

// Variables
long duracion;
int distancia;
bool puertaAbierta = false;

void setup() {
  Serial.begin(9600);
  
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  
  detenerMotor();
  Serial.println("Sistema listo - Puerta cerrada");
}

void loop() {
  distancia = medirDistancia();
  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");

  // Si algo se acerca a 20 cm o menos, abrir si está cerrada
  if (distancia <= 20 && !puertaAbierta) {
    abrirPuerta();
  } 
  // Si ya no hay nadie cerca y la puerta está abierta
  else if (distancia > 15 && puertaAbierta) {
    Serial.println("Nada cerca, esperando antes de cerrar...");
    delay(3600); // Esperar
    cerrarPuerta();
  }

  delay(200);
}

// --- FUNCIONES ---

int medirDistancia() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  
  duracion = pulseIn(ECHO, HIGH, 25000); // Timeout de seguridad
  int cm = duracion * 0.034 / 2;
  return cm;
}

void abrirPuerta() {
  Serial.println("Abriendo puerta...");
  analogWrite(ENA, 250);  // Velocidad de apertura
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  delay(3000);            // Tiempo que tarda en abrir
  detenerMotor();
  puertaAbierta = true;
  Serial.println("Puerta abierta.");
}

void cerrarPuerta() {
  Serial.println("Cerrando puerta...");
  analogWrite(ENA, 250);  // Velocidad de cierre
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  delay(3200);            // Tiempo que tarda en cerrar
  detenerMotor();
  puertaAbierta = false;
  Serial.println("Puerta cerrada.");
}

void detenerMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);
}