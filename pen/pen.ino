#include <Adafruit_ILI9341.h>

// CS, DC, MOSI, SCK, RESET, MISO
Adafruit_ILI9341 tft(1, 42, 41, 40, 2, 39);

void setup() {
  Serial.begin(115200);
  tft.begin();
}

void loop() {
  tft.fillScreen(ILI9341_RED);
  Serial.println("RED");
  delay(1000);
  tft.fillScreen(ILI9341_GREEN);
  Serial.println("GREEN");
  delay(1000);
  tft.fillScreen(ILI9341_BLUE);
  Serial.println("BLUE");
  delay(1000);
}
