#include <Adafruit_ILI9341.h>

Adafruit_ILI9341 tft(1, 42, 41, 40, 2, 39);

void setup() {
  Serial.begin(115200);
  tft.begin();
}

void loop() {
  Serial.print("ID: ");
  for (int i = 1; i <= 3; i++) {
    Serial.print(tft.readcommand8(0xD3, i), HEX);
    Serial.print(" ");
  }
  Serial.println();
  delay(1000);
}
