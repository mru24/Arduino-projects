#ifndef DATA_H
#define DATA_H

#include <MD_Parola.h>
#include <Arduino.h>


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
  const char* text;
  uint16_t speed;
  uint16_t pause;
  textPosition_t position;
};

animations animList[] = {
  { 
    PA_RANDOM, 
    PA_RANDOM, 
    "Hello", 
    50, 
    5000, 
    PA_CENTER 
  },
  { 
    PA_SCROLL_LEFT, 
    PA_SCROLL_LEFT, 
    "mru2_loves_8bit_computers", 
    100, 
    10, 
    PA_LEFT 
  },
  { 
    PA_SCROLL_LEFT, 
    PA_NO_EFFECT, 
    "You Tube", 
    100, 
    5000, 
    PA_LEFT 
  },
  { 
    PA_SCROLL_LEFT, 
    PA_NO_EFFECT, 
    "Followers:", 
    100, 
    5000, 
    PA_LEFT 
  },
  { 
    PA_SCROLL_LEFT, 
    PA_NO_EFFECT, 
    "", 
    100, 
    5000, 
    PA_LEFT 
  },
  // { PA_SCROLL_LEFT, PA_NO_EFFECT, "Test", 100, 4000, PA_LEFT },
  // { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 5000, PA_LEFT },
  // { PA_SCROLL_LEFT, PA_NO_EFFECT, 100, 4000, PA_LEFT },
  // { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 5000, PA_LEFT },
  // { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 5000, PA_LEFT },
  // { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 5000, PA_LEFT },
  // { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 7000, PA_LEFT },
  // { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 7000, PA_LEFT },
  // { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 7000, PA_LEFT },
  // { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 7000, PA_LEFT },
  // { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 7000, PA_LEFT },
  // { PA_SCROLL_LEFT, PA_NO_EFFECT, 150, 7000, PA_LEFT },
};

int i=0,j=0;

#endif