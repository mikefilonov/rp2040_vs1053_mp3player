#pragma once


#include "Adafruit_VS1053.h"

#include <SD.h>

#include "navigation.h"
#include "player.h"

enum PlayerState { 
  PLAYER_STATE_NO_SD_DETECTED,
  PLAYER_STATE_NO_TRACK_SELECTED,
  PLAYER_STATE_READY
 }; 

#define CARDCS 29       // Card chip select pin

SPIClassRP2040 SPI1_bus(spi1, 28, 29, 26, 27);



class Mp3PlayerController :
    public NavigationWheelController,
    public VS1053PlayerEvents {
  protected:
    Adafruit_VS1053_FilePlayer* musicPlayer;
    PlayerState state = PlayerState::PLAYER_STATE_NO_SD_DETECTED;
    int playbackSpeed = 1;

    uint8_t minVolume = 0;
    uint8_t maxVolume = 20;
    uint8_t currentVolume = 5;
    uint8_t vs1053volumes[21] = {
    255, 128,
    /* +8 */ 100, 78, 70, 64, 56, 48,
    /* +4 */ 40, 34, 30, 24, 20, 16, 12, 8,
    /* +1 */ 4, 3, 2, 1, 0};

    char currentFile[256] = {0};

  public:
    void setMusicPlayer(Adafruit_VS1053_FilePlayer* mp) {
      musicPlayer = mp;
    }

    bool findNextFile(bool backwards = false) {
      bool fileFound = false;
      char prevFile[256] = {0};

      if (state == PlayerState::PLAYER_STATE_NO_SD_DETECTED) {
        SD.end();
        SD.begin(CARDCS, SPI1_bus);
        state = PlayerState::PLAYER_STATE_NO_TRACK_SELECTED;
      }

      File root = SD.open("/");
      if (!root) {
        Serial.println("can't open root");
        SD.end();
        SD.begin(CARDCS, SPI1_bus);
        root = SD.open("/");

        if (!root) {
          return false;
        } 
      }

      while (true) {
        File entry = root.openNextFile();

        if (!entry) {
          // no more files, break the loop
          Serial.println("no more files");
          state = PlayerState::PLAYER_STATE_NO_SD_DETECTED;
          break;
        }
        Serial.printf("open: %s, current: %s, prev: %s\n", entry.name(), currentFile, prevFile);
        
        if (!entry.isFile()) {
          // not a file, go to next
          entry.close();
          continue;
        }

        const char* name = entry.name();
        if (name[0] == '.') {
          //ignore files that start with .
          entry.close();
          continue;
        }
        if (!musicPlayer->isMP3File(name)) {
          //not an mp3 file, go to next
          entry.close();
          continue;
        }

        int len = strlen(name);
        if (len >= 250) {
          // name too long for safe processing, go to next
          entry.close();
          continue;
        }

        // found a mp3 file!
        if (!backwards) {
          // choosing next track
          if (strnlen(currentFile, 256) == 0 || // no track selected
            (strnlen(prevFile, 256) > 0 && strncmp(prevFile, currentFile, 256) == 0) // prev track was our current track
            ) {
                strncpy(currentFile, name, len+1);
                entry.close();
                fileFound = true;
                break;
          }
        } else {
          // backward file select
          // no track selected yet, so no backwards search
          if (strnlen(currentFile, 256) == 0)  {
            entry.close();
            break;
          }

          // found current track, but no previous (we are on the first track) - no backward search
          if (strnlen(prevFile, 256) == 0 && strncmp(name, currentFile, 256) == 0) {
            entry.close();
            fileFound = true;
            break;
          }
          // found current track – push previous
          if (strncmp(name, currentFile, 256) == 0) {
              strncpy(currentFile, prevFile, strnlen(prevFile, 256)+1);
              entry.close();
              fileFound = true;
              break;
          }
        }

        // save prev filename
        strncpy(prevFile, name, len+1);
      }
     
      root.close();
      return fileFound;
    }

    void onSelectButtonPress() {
      Serial.println("play/pause");
      if (state == PlayerState::PLAYER_STATE_NO_TRACK_SELECTED 
          || state == PlayerState::PLAYER_STATE_NO_SD_DETECTED) {
        bool found = findNextFile();
        if (found) {
          state = PlayerState::PLAYER_STATE_READY;
        }
      }

      if(state != PlayerState::PLAYER_STATE_READY) {
        return;
      }
      
      if (musicPlayer->stopped()) {
        musicPlayer->startPlayingFile(currentFile);
      } else {
        musicPlayer->pausePlaying(!musicPlayer->paused());
      }
    }


    void onUpButtonPress() {
      playbackSpeed = min(10, playbackSpeed+1);
      musicPlayer->setPlaySpeed(playbackSpeed);
    }

    void onDownButtonPress() {
      playbackSpeed = max(0, playbackSpeed-1);
      musicPlayer->setPlaySpeed(playbackSpeed);
    }


    void playNextFile(bool backwards = false) {
      musicPlayer->stopPlaying();
      delay(100);
      bool found = findNextFile(backwards);
      if (!found) {
        return;
      }
      if (state == PlayerState::PLAYER_STATE_NO_TRACK_SELECTED) {
        state = PlayerState::PLAYER_STATE_READY;
      }

      Serial.printf("start playing %s\n", currentFile);
      musicPlayer->startPlayingFile(currentFile);
      Serial.printf("done %s\n", currentFile);

    }
    
    void onLeftButtonPress() {
      // reset to beginin
      if (musicPlayer->currentTrack) {
        unsigned long currentPosition = musicPlayer->currentTrack.position();

        // random number ~1s
        if (currentPosition > 1024 * 30) {
          musicPlayer->stopPlaying();
          delay(100);
          musicPlayer->startPlayingFile(currentFile);
          return;
        }
      }

      playNextFile(true);
    }

    void onRightButtonPress() {
      playNextFile();
    }

    void setVolume(uint8_t newVolume) {
      currentVolume = max(min(newVolume, maxVolume), minVolume);
      // vs1053volume is reversed = 0 is max, 255 is min
      uint8_t vs1053volume = vs1053volumes[currentVolume];
      Serial.printf("setting volume to c: %d vs1053: %d\n", currentVolume, vs1053volume);

      musicPlayer->setVolume(vs1053volume, vs1053volume);
    }

    void onWheelSpin(int8_t delta) {
      int8_t newVolume = max(min(currentVolume+delta, maxVolume), minVolume);
      if (currentVolume != newVolume) setVolume(newVolume);
    }

    void onMusicPlayerStateChange(bool stopped) {
      if (stopped) {
        Serial.printf("Music stopped, next!");
        onRightButtonPress();
      }
    }

    // not used... yet?
    void onSeekWheelSpin(int8_t delta) {
      //TODO: limit seek position to reasonable number (like don't go to negative number terretory?)
      if (musicPlayer->stopped()) {
        return;
      }
      unsigned long current = musicPlayer->currentTrack.position();
      musicPlayer->pausePlaying(true);

      for (int i = 0; i<10; i++) {
        if (musicPlayer->readyForData()) {
          break;
        }
        delay(10);
      }

      musicPlayer->setVolume(30, 30);
      musicPlayer->currentTrack.seek(delta * 32 * 1024 + current);
      musicPlayer->pausePlaying(false);
    }
};