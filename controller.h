#pragma once


#include "Adafruit_VS1053.h"

#include <SD.h>

#include "navigation.h"

enum PlayerState { 
  PLAYER_STATE_NO_TRACK_SELECTED,
  PLAYER_STATE_READY
 }; 

#define CARDCS 29       // Card chip select pin

SPIClassRP2040 SPI1_bus(spi1, 28, 29, 26, 27);



class Mp3PlayerController : public NavigationWheelController {
  protected:
    Adafruit_VS1053_FilePlayer* musicPlayer;
    PlayerState state = PlayerState::PLAYER_STATE_NO_TRACK_SELECTED;
    int playbackSpeed = 1;

    char currentFile[256] = {0};

  public:
    void setMusicPlayer(Adafruit_VS1053_FilePlayer* mp) {
      musicPlayer = mp;
    }




    bool findNextFile(bool backwards = false) {
      bool fileFound = false;
      char prevFile[256] = {0};
      File root = SD.open("/");
      if (!root) {
        Serial.println("can't open root");
        return false;
      }

      while (true) {
        File entry = root.openNextFile();

        
        if (!entry) {
          // no more files, break the loop
          Serial.println("no more files");
          SD.end();
          SD.begin(CARDCS, SPI1_bus);
          //SD.begin(CARDCS);

          break;
        }
        Serial.printf("open: %s\n", entry.name());
        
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
      Serial.println("hi");
      if (state == PlayerState::PLAYER_STATE_NO_TRACK_SELECTED) {
        bool found = findNextFile();
        Serial.printf("found: %s", (found?"yes":"no"));

        if (found) {
          state = PlayerState::PLAYER_STATE_READY;
        }
      }

      if(state != PlayerState::PLAYER_STATE_READY) {
        return;
      }
      
      if (musicPlayer->stopped()) {
        Serial.printf("start playing %s\n", currentFile);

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
    void onLeftButtonPress() {
      if (!musicPlayer->stopped()) {
        musicPlayer->stopPlaying();
      }




      bool found = findNextFile(true);
      if (!found) {
        return;
      }
      if (state == PlayerState::PLAYER_STATE_NO_TRACK_SELECTED) {
        state = PlayerState::PLAYER_STATE_READY;
      }
      if (!musicPlayer->stopped()) {
        musicPlayer->stopPlaying();
      }

      musicPlayer->startPlayingFile(currentFile);
    }

    void onRightButtonPress() {
      if (!musicPlayer->stopped()) {
        musicPlayer->stopPlaying();
      }
      delay(10);
      bool found = findNextFile();
      if (!found) {
        return;
      }
      if (state == PlayerState::PLAYER_STATE_NO_TRACK_SELECTED) {
        state = PlayerState::PLAYER_STATE_READY;
      }


      Serial.printf("start playing %s\n", currentFile);


      musicPlayer->startPlayingFile(currentFile);
    }

    void onWheelSpin(int8_t delta) {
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