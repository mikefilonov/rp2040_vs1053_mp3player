// Specifically for use with the Adafruit Feather, the pins are pre-set here!

// include SPI, MP3 and SD libraries
#include <SPI.h>
#include <SD.h>
#include "Adafruit_VS1053.h"
#include <Adafruit_GFX.h>             // Core graphics library
#include <Fonts/FreeSansBold18pt7b.h> // A custom font
#include <PNGdec.h>


#include <Adafruit_ST7789.h>

#define AUDIOTOOLS_ID3_TAG_ALLOW_NONASCII true


extern "C" {
  #include "id3v2.h"
}

#include "player.h"
#include "volume.h"
#include "navigation.h"
// #include "display.h"


#define TFT_CS  11 // To display chip-select pin
#define TFT_RST  12 // To display reset pin
#define TFT_DC   13 // To display data/command pin
#define TFT_MOSI   10
#define TFT_CLK   7

Adafruit_ST7789 display(TFT_CS, TFT_DC, TFT_MOSI, TFT_CLK, TFT_RST);
PNG png;

#define CARDCS 9        // Card chip select pin


File root;

File audioFile;

  uint16_t lineBuffer[320];

int PNGDraw(PNGDRAW *pDraw) {
  png.getLineAsRGB565(pDraw, lineBuffer, PNG_RGB565_LITTLE_ENDIAN, 0xffffffff);
  display.startWrite();
  display.setAddrWindow(0, pDraw->y, pDraw->iWidth, 1);
  for (int x = 0; x<pDraw->iWidth; x++) {
     display.writePixel(x, pDraw->y, lineBuffer[x]);
  }
  //display.pushColors(lineBuffer, pDraw->iWidth);
  display.endWrite();


    return 1;
} /* PNGDraw() */


void print_frame(const char *id, const uint8_t *data, uint32_t size) {
    Serial.printf("Frame ID: %s, Size: %u bytes\n", id, size);
    
    // Print text frames (starting with 'T')
    if (id[0] == 'T' && size > 1) {
        uint8_t encoding = data[0];
        Serial.printf("  Encoding: %u\n", encoding);
        Serial.printf("  Text: ");
        for (uint32_t i = 1; i < size && i < 100; i++) {
            if (data[i] >= 32 && data[i] < 127) {
                Serial.print((char)data[i]);
            }
        }
        Serial.printf("\n");
    }

    if (strncmp(id, "APIC", 4) == 0) {
      uint8_t encoding = data[0];
      Serial.printf("  Encoding: %u\n", encoding);

      char* mime_type = (char*)(data + 1);
      Serial.printf("  MIME type: %s\n", mime_type);


      uint8_t mime_len = strlen(mime_type);
      uint8_t image_type = data[1 + mime_len + 1];
      Serial.printf("  Picture type: %u\n", image_type);


      char* description = (char*)(data + 1 + mime_len + 2);
      Serial.printf("  Description: %s\n", description);


      uint8_t png_start = 1 + mime_len + 2 + strlen(description)+1;

      uint8_t* png_data = (uint8_t*)(data + png_start);
      Serial.printf("  PNG Data:: %d %d %d\n", png_data[0], png_data[1], png_data[2]);

      int rc = png.openRAM((uint8_t *)png_data, size - png_start, PNGDraw);
      if (rc == PNG_SUCCESS) {
          Serial.printf("image specs: (%d x %d), %d bpp, pixel type: %d\n", png.getWidth(), png.getHeight(), png.getBpp(), png.getPixelType());
          png.decode(NULL, 0);
      }



    }
}


void setup() {
  Serial.begin(115200);

  // Wait for serial port to be opened, remove this line for 'standalone' operation
  while (!Serial) { delay(1); }
  delay(500);
  Serial.println("\n\nAdafruit VS1053 Feather Test");

  playerSetup();
  volumeSetup();
  navigationSetup();
  //displaySetup();

  display.init(240, 320);
  display.setRotation(0);
  display.fillScreen(0);
  display.println(F("Hello"));
  display.setSPISpeed(40000000);


  if (!SD.begin(CARDCS)) {
    Serial.println(F("SD failed, or not present"));
    while (1)
      ;  // don't do anything more
  }
  Serial.println("SD OK");


  audioFile = SD.open("/1.mp3");

  ID3Parser parser;
  id3_parser_init(&parser, print_frame);

  uint8_t buffer[4096];
  size_t bytes_read;

  while (audioFile.available() && parser.state != STATE_DONE) {
    int bytes_read = audioFile.read((uint8_t *)buffer, 4096);
    if (bytes_read > 0) {
      id3_parser_feed(&parser, buffer, bytes_read);
    }
  }
  // close the file:
  audioFile.close();

}





void loop() {
  volumeLoop(getMusicPlayer());
  navigationLoop(getMusicPlayer());
  //displayLoop();
  delay(10);


}



/// File listing helper
void printDirectory(File dir, int numTabs) {
  while (true) {

    File entry = dir.openNextFile();
    if (!entry) {
      // no more files
      //Serial.println("**nomorefiles**");
      break;
    }
    for (uint8_t i = 0; i < numTabs; i++) {
      Serial.print('\t');
    }
    Serial.print(entry.name());
    if (entry.isDirectory()) {
      Serial.println("/");
      printDirectory(entry, numTabs + 1);
    } else {
      // files have sizes, directories do not
      Serial.print("\t\t");
      Serial.println(entry.size(), DEC);
    }
    entry.close();
  }
}
