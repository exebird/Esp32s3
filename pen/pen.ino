#include <Adafruit_ILI9341.h>

// CS, DC, MOSI, SCK, RESET, MISO
Adafruit_ILI9341 tft(1, 47, 41, 40, 2, 39);

void setup() {
  Serial.begin(115200);
  tft.begin(1000000);  // slow speed
}

void loop() {
  uint16_t colors[] = {ILI9341_RED, ILI9341_GREEN, ILI9341_BLUE};
  for (uint16_t c : colors) {
    tft.fillScreen(c);
    Serial.print("ID: ");
    for (int i = 1; i <= 3; i++) {
      Serial.print(tft.readcommand8(0xD3, i), HEX);
      Serial.print(" ");
    }
    Serial.println();
    delay(1000);
  }
}
