#ifndef NAVIGATION_H
#define NAVIGATION_H

#include <Adafruit_seesaw.h>
#include <Adafruit_VS1053.h>

#define SS_SWITCH_SELECT 1
#define SS_SWITCH_UP 2
#define SS_SWITCH_LEFT 3
#define SS_SWITCH_DOWN 4
#define SS_SWITCH_RIGHT 5

#define SEESAW_ADDR 0x49

void navigationSetup();
void navigationLoop(Adafruit_VS1053_FilePlayer* musicPlayer);

#endif
