
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

// Uncomment according to your hardware type
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
//#define HARDWARE_TYPE MD_MAX72XX::GENERIC_HW

// Defining size, and output pins
#define MAX_DEVICES 8
#define CS_PIN D8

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

int i=0;

void setup() {
  Serial.begin(9600);
  d.setZone(0, 0, 3);
  d.begin();
  d.setIntensity(10); // (0-15)
  d.displayClear();
}

void loop() {
  if (d.displayAnimate()){
    if(i == ARRAY_SIZE(animList)) i=0;
    d.displayZoneText(0, msg[i], animList[i].position, animList[i].speed,animList[i].pause, animList[i].anim_in, animList[i].anim_out);
    d.displayReset();      
    if(!d.displayAnimate()) i++;
  }
  
  
}
