#ifndef VOLUME_H
#define VOLUME_H

#include <Adafruit_seesaw.h>
#include <seesaw_neopixel.h>
#include <Adafruit_VS1053.h>

#define VSS_SWITCH 24
#define VSS_NEOPIX 6
#define VOLUME_SEESAW_ADDR 0x36

void volumeSetup();
void volumeLoop(Adafruit_VS1053_FilePlayer* musicPlayer);

#endif
