#ifndef PLAYER_H
#define PLAYER_H

#include <Adafruit_VS1053.h>

void playerSetup();
void playerLoop();

Adafruit_VS1053_FilePlayer* getMusicPlayer();
#endif
