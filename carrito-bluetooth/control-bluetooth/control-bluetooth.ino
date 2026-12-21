// Carrito controlado por Bluetooth HC-06 

#define  stop     0
#define  forward  1
#define  back     2
#define  left     3
#define  right    4

bool conectado = false;  // bandera para saber si ya se recibió algo

// Motor 1
void motor1(int steep1, int steep2) {
   analogWrite(5, steep1);
   analogWrite(6, steep2); 
}

// Motor 2
void motor2(int steep1, int steep2) {
   analogWrite(9, steep1);
   analogWrite(10, steep2); 
}

// Dirección de motores
void motor(int dir, int speed1, int speed2) {  
  switch (dir) {
    case stop:
      motor1(0, 0);
      motor2(0, 0);
      break;

    case forward:  
      motor1(speed1, 0);
      motor2(speed2, 0);
      break;

    case back:  
      motor1(0, speed1);
      motor2(0, speed2);
      break;

    case left:  
      motor1(speed1, 0); 
      motor2(0, speed2); 
      break;

    case right: 
      motor1(0, speed1); 
      motor2(speed2, 0); 
      break;
  }
}

void setup() {
  Serial.begin(9600); 
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);

  motor(stop, 0, 0); 
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();
    conectado = true;  // Se recibió algo, ya hay comunicación

    switch(command) {
      case 'F': motor(forward,180,180); break;  // adelante
      case 'B': motor(back,180,180); break;     // atrás
      case 'L': motor(left,180,180); break;     // izquierda
      case 'R': motor(right,180,180); break;    // derecha
      case 'S': motor(stop,0,0); break;         // stop
    }
  } 
  else if (!conectado) {
    // Si aún no hay conexión, asegurarse de que esté detenido
    motor(stop, 0, 0);
  }
}