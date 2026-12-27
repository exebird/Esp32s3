#include <Arduino.h>

const int CS = 1, DC = 47, RST = 2, MOSI_PIN = 41, SCK_PIN = 40, TCS = 21;

void send(uint8_t b) {
  for (int i = 7; i >= 0; i--) {
    digitalWrite(MOSI_PIN, (b >> i) & 1);
    digitalWrite(SCK_PIN, HIGH);
    digitalWrite(SCK_PIN, LOW);
  }
}

void cmd(uint8_t c) {
  digitalWrite(DC, LOW);
  send(c);
  digitalWrite(DC, HIGH);
}

void setup() {
  Serial.begin(115200);
  for (int p : {CS, DC, RST, MOSI_PIN, SCK_PIN, TCS}) pinMode(p, OUTPUT);
  digitalWrite(TCS, HIGH);
  digitalWrite(SCK_PIN, LOW);
  digitalWrite(CS, HIGH);
  digitalWrite(RST, LOW);
  delay(20);
  digitalWrite(RST, HIGH);
  delay(150);
  digitalWrite(CS, LOW);
  cmd(0x01); delay(150);
  cmd(0x11); delay(150);
  cmd(0x3A); send(0x55);
  cmd(0x29);
}

void loop() {
  uint16_t colors[] = {0xF800, 0x07E0, 0x001F};  // red, green, blue
  const char* names[] = {"RED", "GREEN", "BLUE"};
  for (int i = 0; i < 3; i++) {
    Serial.println(names[i]);
    cmd(0x2A); send(0); send(0); send(0); send(239);
    cmd(0x2B); send(0); send(0); send(1); send(63);
    cmd(0x2C);
    for (long n = 0; n < 76800; n++) {
      send(colors[i] >> 8);
      send(colors[i] & 255);
    }
    delay(1500);
  }
}
