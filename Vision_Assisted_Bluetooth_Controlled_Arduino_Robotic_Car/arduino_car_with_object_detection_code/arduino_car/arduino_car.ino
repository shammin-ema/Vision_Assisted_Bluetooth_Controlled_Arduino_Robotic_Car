#include <SoftwareSerial.h>

// HC-05 on pins 2 (RX) and 3 (TX)
SoftwareSerial BT(2, 3);  // RX, TX

// Motor driver pins (L293D)
#define ENA 5
#define IN1 8
#define IN2 9

#define ENB 6
#define IN3 10
#define IN4 11

char cmd = 'S';   // current command (default: Stop)

// Change this for speed (0–255)
const int MOTOR_SPEED = 200;

void setup() {
  // Debug serial (optional, can see in Serial Monitor)
  Serial.begin(9600);

  // Bluetooth
  BT.begin(9600);   // HC-05 default baud

  // Motor pins
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Enable motors with initial speed
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);

  // Start with car stopped
  stopCar();
}

void loop() {
  // Read command from Bluetooth
  if (BT.available()) {
    cmd = BT.read();
    Serial.print("BT cmd: ");
    Serial.println(cmd);
  }

  // Act on the last received command
  switch (cmd) {
    case 'F':
      forward();
      break;

    case 'B':
      backward();
      break;

    case 'L':
      leftTurn();
      break;

    case 'R':
      rightTurn();
      break;

    case 'S':
    default:
      stopCar();
      break;
  }

  delay(20);  // small delay for stability
}

// ============ MOTOR FUNCTIONS ============

void forward() {
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void leftTurn() {
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);

  // Left side backward, right side forward
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void rightTurn() {
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);

  // Left side forward, right side backward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
