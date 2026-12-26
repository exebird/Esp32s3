#include <Arduino.h>

int pins[] = {1, 2, 42, 41, 40, 39, 21};
const char* names[] = {"CS", "RESET", "DC", "MOSI", "SCK", "MISO", "T_CS"};

void setup() {
  Serial.begin(115200);
  pinMode(4, INPUT_PULLDOWN);  // test pin
  for (int p : pins) {
    pinMode(p, OUTPUT);
    digitalWrite(p, LOW);
  }
}

void loop() {
  String found = "";
  for (int i = 0; i < 7; i++) {
    digitalWrite(pins[i], HIGH);
    delay(5);
    if (digitalRead(4)) found += String(names[i]) + " (GPIO " + pins[i] + ") ";
    digitalWrite(pins[i], LOW);
    delay(5);
  }
  Serial.println(found == "" ? "nothing" : "OK: " + found);
  delay(1000);
}
