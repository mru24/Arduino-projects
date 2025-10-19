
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

void setup() {
  d.begin();
  d.setIntensity(10); // (0-15)
  d.displayClear();
}

void loop() {
  d.print("Some nice text");
  delay(200);
  
}
