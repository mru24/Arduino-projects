
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

#include <ESP8266WiFi.h>
#include <DNSServer.h>
#include <ESP8266WebServer.h>

#include <WiFiManager.h> 

std::unique_ptr<ESP8266WebServer> server;
void handleRoot() {
  Serial.println("handleRoot");
  server->send(200, "text/html", "<div style='width:80%;margin:auto;'>hello from esp8266!</div>");
}

void handleNotFound() {
  String message = "File Not Found\n\n";
  message += "URI: ";
  message += server->uri();
  message += "\nMethod: ";
  message += (server->method() == HTTP_GET) ? "GET" : "POST";
  message += "\nArguments: ";
  message += server->args();
  message += "\n";
  for (uint8_t i = 0; i < server->args(); i++) {
    message += " " + server->argName(i) + ": " + server->arg(i) + "\n";
  }
  server->send(404, "text/plain", message);
}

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

int i=0;

void setup() {
  Serial.begin(115200);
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

  server.reset(new ESP8266WebServer(WiFi.localIP(), 80));

  server->on("/", handleRoot);

  server->on("/inline", []() {
    server->send(200, "text/plain", "this works as well");
  });

  server->onNotFound(handleNotFound);

  server->begin();
  Serial.println("HTTP server started");
  Serial.println(WiFi.localIP());


  d.setZone(1, 0, 3);
  d.begin();
  d.setIntensity(5); // (0-15)
  d.displayClear();
}

void loop() {
  server->handleClient();

  if (d.displayAnimate()){
    if(i == ARRAY_SIZE(animList)) i=0;
    d.displayZoneText(0, msg[i], animList[i].position, animList[i].speed,animList[i].pause, animList[i].anim_in, animList[i].anim_out);
    d.displayReset();      
    if(!d.displayAnimate()) i++;
  }  
}
