#include "player.h"


// These are the pins used
// Feather RP2040

// #define VS1053_CLK 26
// #define VS1053_MOSI 27
// #define VS1053_MISO 28
// #define VS1053_CS 13
// #define VS1053_RESET 24  // VS1053 reset pin
// #define VS1053_DREQ 6  // VS1053 Data request, ideally an Interrupt pin
// #define VS1053_DCS 25   // VS1053 Data/command select pin (output)
// #define CARDCS 29       // Card chip select pin


// Adafruit_VS1053_FilePlayer musicPlayer =
//   Adafruit_VS1053_FilePlayer(
//       VS1053_MOSI,VS1053_MISO,VS1053_CLK,VS1053_RESET,VS1053_CS,VS1053_DCS,VS1053_DREQ,CARDCS
//   );


// SPO0 configuration:

#define VS1053_RESET 6  // VS1053 reset pin
#define VS1053_CS 1
#define VS1053_DCS 25   // VS1053 Data/command select pin (output)
#define VS1053_DREQ 24  // VS1053 Data request, ideally an Interrupt pin
#define CARDCS 29       // Card chip select pin


Adafruit_VS1053_FilePlayer musicPlayer =
  Adafruit_VS1053_FilePlayer(
      VS1053_RESET,VS1053_CS,VS1053_DCS,VS1053_DREQ,CARDCS
  );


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


  //musicPlayer.setVolume(30, 30);

  musicPlayer.useInterrupt(VS1053_FILEPLAYER_PIN_INT);
}


void playerLoop() {
}

Adafruit_VS1053_FilePlayer* getMusicPlayer() {
  return &musicPlayer;
}
