#include "data.h"
#include "yt.h"
#include "wf.h"

#include <MD_MAX72xx.h>
#include <SPI.h>

#include <WiFiClientSecure.h>
#include <ESP8266WiFi.h>
#include <YoutubeApi.h>
#include <ArduinoJson.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW

#define MAX_DEVICES 8
#define CS_PIN D8
#define CLK_PIN   D5
#define DATA_PIN  D7

MD_Parola d = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);
WiFiClientSecure client;
YoutubeApi api(API_KEY, client);

void getStats() {
  if(api.getChannelStatistics(CHANNEL_ID)) {
		Serial.println("\n---------Stats---------");

		Serial.print("Subscriber Count: ");
		Serial.println(api.channelStats.subscriberCount);

		Serial.print("View Count: ");
		Serial.println(api.channelStats.viewCount);

		Serial.print("Video Count: ");
		Serial.println(api.channelStats.videoCount);

		// Probably not needed :)
		//Serial.print("hiddenSubscriberCount: ");
		//Serial.println(api.channelStats.hiddenSubscriberCount);

		Serial.println("------------------------");
	}
}

void setup() {
  Serial.begin(115200);

	// Set WiFi to 'station' mode and disconnect
	// from the AP if it was previously connected
	WiFi.mode(WIFI_STA);
	WiFi.disconnect();
	delay(100);

	// Connect to the WiFi network
	Serial.print("\nConnecting to WiFi: ");
	Serial.println(ssid);
	WiFi.begin(ssid, password);
	while (WiFi.status() != WL_CONNECTED) {
		Serial.print(".");
		delay(500);
	}
	Serial.println("\nWiFi connected!");
	Serial.print("IP address: ");
	IPAddress ip = WiFi.localIP();
	Serial.println(ip);

	#ifdef ESP8266
	// Required if you are using ESP8266 V2.5 or above
	client.setInsecure();
	#endif

  d.begin();
  d.setIntensity(2);
  d.displayClear();
}

void loop() {
  if (d.displayAnimate()){
    if(i == ARRAY_SIZE(animList)) i=0;
    if(j == 5) j=0;
    if(j == 0) getStats();
    d.displayZoneText(0, animList[i].text, animList[i].position, animList[i].speed,animList[i].pause, animList[i].anim_in, animList[i].anim_out);
    d.displayReset();      
    if(!d.displayAnimate()) {
      i++;
      j++;
    }
  }  
  
}
