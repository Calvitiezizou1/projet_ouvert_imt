#include <Arduino.h>
#include <Wire.h>
#include <DFRobot_PAJ7620U2.h>
// ficehier de config
#include "config.h"
#include "data.h"
// fichier de sensors
#include "sensors/sens0315.h"
#include "sensors/bh1750.h"
// fichier de l'ecran 
#include "display/screen.h"

#define SDA_PIN 1 
#define SCL_PIN 2

SensorData data ; 
bool gestureOK = false;
bool lightOK = false;
bool screenOK = false;


void setup() {
  Serial.begin(115200);// init 
  delay(3000);
  Wire.begin(I2C_SDA,I2C_SCL, I2C_FREQ); // on connect le branché en GIO1 et GIO2
  
  gestureOK = Gesture::init(); // On initiatile le capteur . vrai si il est la faux sinon
  Serial.printf("Gesture: %s\n", gestureOK ? "OK" : "ABSENT"); 
  screenOK = Screen::init();
  Serial.printf("Screen: %s\n", screenOK ? "OK" : "ABSENT"); 
  lightOK = Light::init() ; 
  Serial.printf("BH1750: %s\n", lightOK ? "OK" : "ABSENT"); 
}
void loop()
{
  static uint32_t last = 0;
  if (millis() - last >= 50) {        
    last = millis();
    if (gestureOK) Gesture::update();
  }

  static String prev = "";
  if (data.gestureName != prev) {    
    prev = data.gestureName;
    Serial.printf("Geste: %s\n", data.gestureName.c_str());
  }

  static uint32_t lastLux = 0;
  if (lightOK && millis() - lastLux >= 500) {   // lux toutes les 500 ms
    lastLux = millis();
    Light::update();
    Serial.printf("Lux: %.1f\n", data.lux);
  }
  
  Screen::draw(data);
}