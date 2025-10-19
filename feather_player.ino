#include <Arduino.h>

#include <SPI.h>
#include <SD.h>
#include "Adafruit_VS1053.h"

#include "player.h"
#include "navigation.h"
#include "controller.h"

#define DEBUG 1

Mp3PlayerController ctr;

void setup() {
  Serial.begin(115200);

  #if defined(DEBUG)
    //Wait for serial port to be opened, remove this line for 'standalone' operation
    while (!Serial) { delay(1); }
    delay(500);
    Serial.println("\n\nAdafruit VS1053 Feather Test");
  #endif

  navigationSetup();
  playerSetup();

  ctr.setMusicPlayer(getMusicPlayer());
  ctr.setVolume(7);
}

void loop() {
  navigationLoop(&ctr);
  playerLoop(&ctr);
  delay(10);
}

