
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <SD.h>

#include <ESP8266WiFi.h>
#include <WiFiManager.h> 

#define SD_CS D4
File Textfile;

const int MAX_LINES = 20;
const int MAX_LENGTH = 50;    // Max number of lines to store in the array
char theArray[MAX_LINES][MAX_LENGTH];     // Array to store lines from the file
int lineCount = 0;          // Variable to track how many lines have been read

// Uncomment according to your hardware type
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
//#define HARDWARE_TYPE MD_MAX72XX::GENERIC_HW

// Defining size, and output pins
#define MAX_DEVICES 8
#define CS_PIN D8
#define CLK_PIN   D5
#define DATA_PIN  D7

// Create a new instance of the MD_Parola class with hardware SPI connection
MD_Parola d = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

/*
struct animations {
  textEffect_t anim_in;   // Animation type
  textEffect_t anim_out;  // Animation type
  const char* textOut;    // Text to display
  uint16_t speed;         // Animation   speed (multiplier for library default)
  uint16_t pause;         // pause   (multiplier for library default)
  textPosition_t position;
};
*/

struct animations {
  textEffect_t anim_in;
  textEffect_t anim_out;
  uint16_t speed;
  uint16_t pause;
  textPosition_t position;
};

animations animList[] = {
  { PA_RANDOM, PA_RANDOM, 100, 10000, PA_CENTER },
  { PA_SCROLL_LEFT, PA_SCROLL_LEFT, 100, 10, PA_LEFT },
  { PA_SCROLL_LEFT, PA_NO_EFFECT, 100, 4000, PA_LEFT },
  { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 5000, PA_LEFT },
  { PA_SCROLL_LEFT, PA_NO_EFFECT, 100, 4000, PA_LEFT },
  { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 5000, PA_LEFT },
  { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 5000, PA_LEFT },
  { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 5000, PA_LEFT },
  { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 7000, PA_LEFT },
  { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 7000, PA_LEFT },
  { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 7000, PA_LEFT },
  { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 7000, PA_LEFT },
  { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 7000, PA_LEFT },
  { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 7000, PA_LEFT },
};

const char *msg[] = {
  "0db.pl",
  "Twoj poziom odniesienia  ",
  "Followers: ",
  "63,800",
  "Views:",
  "5,763,669",
  "Videos:",
  "421",
  "instagram.com",
  "/ 0db.pl",
  "facebook.com",
  "/ 0dBpl",
  "twitter.com",
  "/ 0db_pl",
};

int animLine=0;

void setup() {
  Serial.begin(115200);
  Serial.println("Starting...");

  if(!SD.begin(SD_CS)) {
    Serial.println("SD CARD Failed...");
    return;
  } else {
    Serial.println("SD CARD Initiated...");
  }

  WiFiManager wm;
  // wm.resetSettings();
  bool res;
  res = wm.autoConnect("AutoConnectAP","password"); // password protected ap

  if(!res) {
    Serial.println("Failed to connect");
  } 
  else {  
    Serial.println("connected...yeey :)");
  }

  d.setZone(1, 0, 3);
  d.begin();
  d.setIntensity(5); // (0-15)
  d.displayClear();

  Textfile = SD.open("test.txt");      
  if (Textfile) {
    while (Textfile.available() && lineCount < MAX_LINES) {
        String line = Textfile.readStringUntil('\n'); // Read a line
        line.trim();  // Remove whitespace

        if (line.length() > 0 && line.length() < MAX_LENGTH) {
            line.toCharArray(theArray[lineCount], MAX_LENGTH);
            Serial.println(theArray[lineCount]); // Print for debugging
            lineCount++;
        }
    }
    Textfile.close();    
    printArray();
  }
  else  {
    Serial.println("Text file could not be opened"); 
  }
}

void loop() {

  if (d.displayAnimate()){
    if(animLine == ARRAY_SIZE(animList)) animLine=0;
    d.displayZoneText(0, msg[animLine], animList[animLine].position, animList[animLine].speed,animList[animLine].pause, animList[animLine].anim_in, animList[animLine].anim_out);
    d.displayReset();      
    if(!d.displayAnimate()) animLine++;
  }  
}

void printArray() {
  Serial.println("\nThe array contains :\n");
  for (int line = 0; line < 15; line++) {
    Serial.println(theArray[line]);
  }
}
