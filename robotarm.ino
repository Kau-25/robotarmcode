#include <AccelStepper.h>

// Z-axis
#define Z_STEP_PIN    46
#define Z_DIR_PIN     48
#define Z_ENABLE_PIN  62

// Y-axis
#define Y_STEP_PIN    60
#define Y_DIR_PIN     61
#define Y_ENABLE_PIN  56

// X-axis
#define X_STEP_PIN    54
#define X_DIR_PIN     55
#define X_ENABLE_PIN  38

// E1-axis
#define E1_STEP_PIN   36
#define E1_DIR_PIN    34
#define E1_ENABLE_PIN 30

// E0-axis
#define E0_STEP_PIN   26
#define E0_DIR_PIN    28
#define E0_ENABLE_PIN 24

AccelStepper stepperZ(AccelStepper::DRIVER, Z_STEP_PIN, Z_DIR_PIN);
AccelStepper stepperY(AccelStepper::DRIVER, Y_STEP_PIN, Y_DIR_PIN);
AccelStepper stepperX(AccelStepper::DRIVER, X_STEP_PIN, X_DIR_PIN);
AccelStepper stepperE1(AccelStepper::DRIVER, E1_STEP_PIN, E1_DIR_PIN);
AccelStepper stepperE0(AccelStepper::DRIVER, E0_STEP_PIN, E0_DIR_PIN);

void setup() {
  Serial.begin(9600);

  pinMode(Z_ENABLE_PIN, OUTPUT);
  pinMode(Y_ENABLE_PIN, OUTPUT);
  pinMode(X_ENABLE_PIN, OUTPUT);
  pinMode(E1_ENABLE_PIN, OUTPUT);
  pinMode(E0_ENABLE_PIN, OUTPUT);

  digitalWrite(Z_ENABLE_PIN, LOW);
  digitalWrite(Y_ENABLE_PIN, LOW);
  digitalWrite(X_ENABLE_PIN, LOW);
  digitalWrite(E1_ENABLE_PIN, LOW);
  digitalWrite(E0_ENABLE_PIN, LOW);

  stepperZ.setMaxSpeed(1500);
  stepperZ.setAcceleration(500);

  stepperY.setMaxSpeed(1000);
  stepperY.setAcceleration(500);

  stepperX.setMaxSpeed(1500);
  stepperX.setAcceleration(500);

  stepperE1.setMaxSpeed(1500);
  stepperE1.setAcceleration(500);

  stepperE0.setMaxSpeed(1500);
  stepperE0.setAcceleration(500);

  Serial.println("Stepper Control Ready:");
  Serial.println("'w/s'=Z, 'i/k'=Y, 'a/d'=X, 'o/l'=E1, 'u/j'=E0 | 'e'=Enable, 'x'=Disable");
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();

    switch (command) {
      // Z-axis
      case 'w': stepperZ.move(1000); break;
      case 's': stepperZ.move(-1000); break;

      // Y-axis
      case 'i': stepperY.move(1000); break;
      case 'k': stepperY.move(-1000); break;

      // X-axis
      case 'd': stepperX.move(1000); break;
      case 'a': stepperX.move(-1000); break;

      // E1-axis
      case 'o': stepperE1.move(1000); break;
      case 'l': stepperE1.move(-1000); break;

      // E0-axis
      case 'u': stepperE0.move(1000); break;
      case 'j': stepperE0.move(-1000); break;

      // Enable all
      case 'e':
        digitalWrite(Z_ENABLE_PIN, LOW);
        digitalWrite(Y_ENABLE_PIN, LOW);
        digitalWrite(X_ENABLE_PIN, LOW);
        digitalWrite(E1_ENABLE_PIN, LOW);
        digitalWrite(E0_ENABLE_PIN, LOW);
        Serial.println("Motors Enabled");
        break;
      // Disable all
      case 'x':
        digitalWrite(Z_ENABLE_PIN, HIGH);
        digitalWrite(Y_ENABLE_PIN, HIGH);
        digitalWrite(X_ENABLE_PIN, HIGH);
        digitalWrite(E1_ENABLE_PIN, HIGH);
        digitalWrite(E0_ENABLE_PIN, HIGH);
        Serial.println("Motors Disabled");
        break;

      default:
        Serial.println("Unknown command.");
        break;
    }
  }

  stepperZ.run();
  stepperY.run();
  stepperX.run();
  stepperE1.run();
  stepperE0.run();
}



