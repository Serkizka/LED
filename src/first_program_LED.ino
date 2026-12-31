#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <ESPmDNS.h>
#include <NetworkUdp.h>
#include <ArduinoOTA.h>
#include <UniversalTelegramBot.h>

#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #include "secrets_example.h"
#endif


// NeoPixel Ring simple sketch (c) 2013 Shae Erisson
// Released under the GPLv3 license to match the rest of the
// Adafruit NeoPixel library

#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
 #include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif

// Which pin on the Arduino is connected to the NeoPixels?
#define PIN        16 // On Trinket or Gemma, suggest changing this to 1

// How many NeoPixels are attached to the Arduino?
#define NUMPIXELS 71 // Quantity of pixels

// When setting up the NeoPixel library, we tell it how many pixels,
// and which pin to use to send signals. Note that for older NeoPixel
// strips you might need to change the third parameter -- see the
// strandtest example for more information on possible values.
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_BRG + NEO_KHZ800);

String owner_chat_id = "";


WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client); // This line initializes the bot
unsigned long bot_lasttime;


uint32_t last_ota_time = 0;

int i = 0;
int dir = 1;

//Colors
const uint32_t red = pixels.Color(255, 0, 0);
const uint32_t orange = pixels.Color(255, 20, 0);
const uint32_t yellow = pixels.Color(30, 10, 0);

// void handleMessages(int newMessages) {
// 		for (int m = 0; i < newMessages; m++) {
// 			String incoming_chat_id = bot.messages[i].chat_id;
// 			String text = bot.messages[i].text;

// 		if (owner_chat_id.length() == 0) {
//       owner_chat_id = incoming_chat_id;
//       bot.sendMessage(owner_chat_id, "\n👋 Click /start to feed your pet 🦴🐶🍖");
//     }
		
// 		if (text == "/start") {
// 			bot.sendMessage(incoming_chat_id,
// 			"You can choose: \n"
// 			"/open or /close");
// 			return;
// 		}
// 		if (text == "/open") {
// 			bot.sendMessage(
// 			incoming_chat_id,
// 			"⏱️ For how long should I open it?\n"
// 			"Write seconds from " + String(min_time_to_open) + " to " + String(max_time_to_open)
// 			);
// 			waitingForTime = true;
// 			return;
// 		}
// 		if (text == "/close") {
// 			feeder.write(pos_close);
// 			bot.sendMessage(incoming_chat_id, "Closed ✅");
// 			return;
// 		}
// 		if (waitingForTime) {
// 			int seconds = text.toInt();

// 			waitingForTime = false;
// 			bot.sendMessage(incoming_chat_id, "Open for " + String(seconds) + " seconds");
// 			feeder.write(pos_open);
// 			delay(seconds * 1000);
// 			feeder.write(pos_close);
// 			bot.sendMessage(incoming_chat_id, "Done ✅");
// 			bot.sendMessage(incoming_chat_id, "\nClick /start to feed your pet 🦴🐶🍖");
// 			return;
// 		}
// 	}
// }

void setup() {
pixels.begin(); // INITIALIZE NeoPixel strip object (REQUIRED)
pixels.clear();
pixels.show();

  Serial.begin(115200);
  Serial.println("Booting");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.waitForConnectResult() != WL_CONNECTED) {
    Serial.println("Connection Failed! Rebooting...");
    delay(5000);
    ESP.restart();
  }

    ArduinoOTA
    .onStart([]() {
      String type;
      if (ArduinoOTA.getCommand() == U_FLASH) {
        type = "sketch";
      } else {  // U_SPIFFS
        type = "filesystem";
      }

      // NOTE: if updating SPIFFS this would be the place to unmount SPIFFS using SPIFFS.end()
      Serial.println("Start updating " + type);
    })
    .onEnd([]() {
      Serial.println("\nEnd");
    })
    .onProgress([](unsigned int progress, unsigned int total) {
      if (millis() - last_ota_time > 500) {
        Serial.printf("Progress: %u%%\n", (progress / (total / 100)));
        last_ota_time = millis();
      }
    })
    .onError([](ota_error_t error) {
      Serial.printf("Error[%u]: ", error);
      if (error == OTA_AUTH_ERROR) {
        Serial.println("Auth Failed");
      } else if (error == OTA_BEGIN_ERROR) {
        Serial.println("Begin Failed");
      } else if (error == OTA_CONNECT_ERROR) {
        Serial.println("Connect Failed");
      } else if (error == OTA_RECEIVE_ERROR) {
        Serial.println("Receive Failed");
      } else if (error == OTA_END_ERROR) {
        Serial.println("End Failed");
      }
    });

  ArduinoOTA.begin();

  Serial.println("Ready");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

unsigned long previousMillis = 0;
void loop() {
  ArduinoOTA.handle();

  unsigned long currentMillis = millis();
  int j = i + dir;
  int n = i + dir * 2;


  if (currentMillis - previousMillis >= 2000) {
  pixels.clear();
  pixels.setPixelColor(i, red);
  pixels.setPixelColor(j, orange);
  pixels.setPixelColor(n, yellow);
  Serial.printf("I: %i\n", i);
  Serial.printf("J: %i\n", j);
  Serial.printf("N: %i\n", n);

  pixels.show();

  i += dir * 3;

    if (i == 0) {
      dir = 1;
    } else if (i >= NUMPIXELS - 1) {
      dir = -1;
    }

    previousMillis = millis();
  }
}



