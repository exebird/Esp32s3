#include <AccelStepper.h>

const int STEP = 21, DIR = 47, EN = 48, UP = 35, DOWN = 36;
AccelStepper motor(AccelStepper::DRIVER, STEP, DIR);

void setup() {
  pinMode(EN, OUTPUT);
  pinMode(UP, INPUT_PULLUP);
  pinMode(DOWN, INPUT_PULLUP);
  digitalWrite(EN, LOW);    // holds position
  motor.setMaxSpeed(600);
  motor.setAcceleration(800);
}

void loop() {
  bool up = digitalRead(UP) == LOW;
  bool down = digitalRead(DOWN) == LOW;
  if (up && !down) motor.moveTo(motor.currentPosition() + 200);
  else if (down && !up) motor.moveTo(motor.currentPosition() - 200);
  else motor.stop();
  motor.run();
}
