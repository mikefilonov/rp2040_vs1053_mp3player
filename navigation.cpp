#include "navigation.h"

Adafruit_seesaw ss;
int32_t encoder_position;


struct buttonType {
  uint8_t pin;
  bool state;
};


buttonType upB, downB, leftB, rigthB, selectB;

buttonType setupButton(uint8_t pin) {
    ss.pinMode(pin, INPUT_PULLUP);
    return {
      pin,
      true
    };
}


bool ifButtonStateChanged(buttonType& button) {
  int current_state = ss.digitalRead(button.pin);
  return (button.state != current_state);
}

void updateButtonState(buttonType& button) {
  button.state = ss.digitalRead(button.pin);
}



void navigationSetup() {
  if (!ss.begin(SEESAW_ADDR)) {
    Serial.println("Couldn't find seesaw on default address");
    while (1) delay(10);
  }
  Serial.println("seesaw started");

  upB = setupButton(SS_SWITCH_UP);
  downB = setupButton(SS_SWITCH_UP);
  leftB = setupButton(SS_SWITCH_LEFT);
  rigthB = setupButton(SS_SWITCH_RIGHT);
  selectB = setupButton(SS_SWITCH_SELECT);

  // get starting position
  encoder_position = ss.getEncoderPosition();
  Serial.println("Turning on interrupts");
  ss.enableEncoderInterrupt();
  ss.setGPIOInterrupts((uint32_t)1 << SS_SWITCH_UP, 1);
}

void navigationLoop(Adafruit_VS1053_FilePlayer* musicPlayer) {
  if (ifButtonStateChanged(selectB)) {
    updateButtonState(selectB);
    if (selectB.state) {
      musicPlayer->startPlayingFile("/1.mp3");
    }
  }
}