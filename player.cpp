#include "player.h"


// These are the pins used
// Feather RP2040
#define VS1053_RESET 8  // VS1053 reset pin
#define VS1053_CS 28    // VS1053 chip select pin (output)
#define VS1053_DCS 29   // VS1053 Data/command select pin (output)
#define CARDCS 9        // Card chip select pin
#define VS1053_DREQ 27  // VS1053 Data request, ideally an Interrupt pin



Adafruit_VS1053_FilePlayer musicPlayer =
  Adafruit_VS1053_FilePlayer(VS1053_RESET, VS1053_CS, VS1053_DCS, VS1053_DREQ, CARDCS);


void playerSetup() {
  if (!musicPlayer.begin()) {  // initialise the music player
    Serial.println(F("Couldn't find VS1053, do you have the right pins defined?"));
    while (1) {
      if (!musicPlayer.begin()) {  //
        Serial.println(F("Couldn't find VS1053"));
        delay(1000);
      }
    }
  }

  Serial.println(F("VS1053 found"));

  //musicPlayer.sineTest(0x44, 500);  // Make a tone to indicate VS1053 is working


  musicPlayer.setVolume(30, 30);

  musicPlayer.useInterrupt(VS1053_FILEPLAYER_PIN_INT);
}


void playerLoop() {
}

Adafruit_VS1053_FilePlayer* getMusicPlayer() {
  return &musicPlayer;
}
