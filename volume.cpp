#include "volume.h"

Adafruit_seesaw vss;
seesaw_NeoPixel vsspixel;

int32_t volume_encoder_position;
bool mute_button_pressed;
bool muted;
int32_t volume;

void volumeSetup() {
  vsspixel = seesaw_NeoPixel(1, VSS_NEOPIX, NEO_GRB + NEO_KHZ800);

  if (!vss.begin(VOLUME_SEESAW_ADDR) || !vsspixel.begin(VOLUME_SEESAW_ADDR)) {
    Serial.println("Couldn't find seesaw on default address");
    while (1) delay(10);
  }
  volume_encoder_position = vss.getEncoderPosition();
  vss.pinMode(VSS_SWITCH, INPUT_PULLUP);
  vsspixel.setBrightness(100);
  vsspixel.show();
}

void volumeLoop(Adafruit_VS1053_FilePlayer* musicPlayer) {
 if (!vss.digitalRead(VSS_SWITCH) && !mute_button_pressed) {
    // mute button pressed
    mute_button_pressed = true;
    muted = !muted;
    if (muted) {
      musicPlayer->setVolume(100, 100);
    } else {
      musicPlayer->setVolume(volume, volume);
    }
  }
  if (vss.digitalRead(VSS_SWITCH)) {
    mute_button_pressed = false;
  }

  int32_t volume_new_position = vss.getEncoderPosition();
  // did we move around?
  if (volume_encoder_position != volume_new_position) {
    Serial.println(volume_new_position);  // display new position
    muted = false;

    volume_encoder_position = volume_new_position;  // and save for next round
    volume = 10 + volume_encoder_position;

    musicPlayer->setVolume(volume, volume);
  }
}
