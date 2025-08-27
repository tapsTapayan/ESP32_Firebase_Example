#define BLYNK_TEMPLATE_ID "TMPL6SfbM0IuU"
#define BLYNK_TEMPLATE_NAME "7 segment display"

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include "config.h"

/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = WIFI_SSID;
char pass[] = WIFI_PASSWORD;


// Select your pin with physical button
const int minusPin = 5;
const int addPin = 18;

int sevenSegment[10][7] = {
  {1,1,1,1,1,1,0},
  {0,1,1,0,0,0,0},
  {1,1,0,1,1,0,1},
  {1,1,1,1,0,0,1},
  {0,1,1,0,0,1,1},
  {1,0,1,1,0,1,1},
  {1,0,1,1,1,1,1},
  {1,1,1,0,0,0,0},
  {1,1,1,1,1,1,1},
  {1,1,1,1,0,1,1}
};

int leds[7][2] = {{V0,12}, {V1,14}, {V2,27}, {V3,26}, {V4,25}, {V5,33}, {V6,32}};
int readingValue = 0;
boolean addPressed = false;
boolean minusPressed = false;
boolean addStatus = false, minusStatus = false;
BlynkTimer timer;
// V7 Widget represents the physical button state

BLYNK_WRITE(V7)
{
  readingValue = map(param.asInt(), 0, 1023, 0, 9); // assigning incoming value from pin V7 to a variable
  for(int i=0; i<7; i++){
    Blynk.virtualWrite(leds[i][0], (sevenSegment[readingValue][i])*255);
    digitalWrite(leds[i][1], sevenSegment[readingValue][i]);
  }
  // You can also use:
  // String i = param.asStr();
  // double d = param.asDouble();
  Serial.print("V7 Slider value is: ");
  Serial.println(readingValue);
}

void segmentedLedWidget()
{
  // Read button
  addPressed = (digitalRead(addPin) == HIGH);
  minusPressed = (digitalRead(minusPin) == HIGH);

  // If state has changed...
  if(addPressed != addStatus || minusPressed != minusStatus) {
    if (addPressed) {
      readingValue = (readingValue+1)%10;
    } else if (minusPressed){
      readingValue = (9+readingValue)%10;
    }
    Blynk.virtualWrite(V7, (113*readingValue));
    for(int i=0; i<7; i++){
      Blynk.virtualWrite(leds[i][0], (sevenSegment[readingValue][i])*255);
      digitalWrite(leds[i][1], sevenSegment[readingValue][i]);
    }
    addStatus = addPressed;
    minusStatus = minusPressed;
  }
}

void setup()
{
  // Debug console
  Serial.begin(115200);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  // You can also specify server:
  //Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, "blynk.cloud", 80);
  //Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, IPAddress(192,168,1,100), 8080);

  // Setup physical button pin (active low)
  pinMode(addPin, INPUT);
  pinMode(minusPin, INPUT);
  for(int i=0; i<7; i++){
    pinMode(leds[i][1], OUTPUT);
  }
  timer.setInterval(200L, segmentedLedWidget);
}

void loop()
{
  Blynk.run();
  timer.run();
}