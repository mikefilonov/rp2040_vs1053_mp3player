#include "display.h"
#include <Adafruit_GFX.h>             // Core graphics library
#include <Fonts/FreeSansBold18pt7b.h> // A custom font


#include <Adafruit_ST7789.h>

#define TFT_CS  11 // To display chip-select pin
#define TFT_RST  12 // To display reset pin
#define TFT_DC   13 // To display data/command pin
#define TFT_MOSI   10
#define TFT_CLK   7

Adafruit_ST7789 display1(TFT_CS, TFT_DC, TFT_MOSI, TFT_CLK, TFT_RST);


void displaySetup() {
  display1.init(240, 320);
  display1.setRotation(1);
  display1.fillScreen(0);
  display1.setTextSize(2, 4);
  display1.println(F("Hello"));
}


void displayLoop() {


}
