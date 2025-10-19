#ifndef PLAYER_H
#define PLAYER_H

#include <Adafruit_VS1053.h>


class VS1053PlayerEvents {
    public:
      virtual void onMusicPlayerStateChange(bool stopped) = 0;
};


void playerSetup();
void playerLoop(VS1053PlayerEvents*);

Adafruit_VS1053_FilePlayer* getMusicPlayer();
#endif
