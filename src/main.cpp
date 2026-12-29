#include <Arduino.h>
#include <Wire.h>
#include <DFRobot_PAJ7620U2.h>

// ficehier de configuration
#include "config.h"
#include "data.h"
// code de sensors
#include "sensors/sens0315.h"
#include "sensors/bh1750.h"
#include "sensors/ina219.h"
// code de l'ecran 
#include "display/screen.h"
//code conrol 
#include "control/control.h"
// code action
#include "actionneurs/lamps.h"
// fichier serveru WEB
#include "network/network.h"
#include "state/state.h"
// void setup() { Serial.begin(115200); delay(3000); pinMode(1, INPUT); pinMode(2, INPUT); }
// void loop() { Serial.printf("SDA=%d SCL=%d\n", digitalRead(1), digitalRead(2)); delay(500); }

SensorData data ; 
Commands cmd;

bool gestureOK = false;
bool lightOK = false;
bool screenOK = false;
bool poweroK = false ;
// void i2cRecover() {
//   pinMode(I2C_SDA, INPUT_PULLUP);
//   pinMode(I2C_SCL, OUTPUT);
//   for (int i = 0; i < 9; i++) {
//     digitalWrite(I2C_SCL, LOW);  delayMicroseconds(5);
//     digitalWrite(I2C_SCL, HIGH); delayMicroseconds(5);
//   }
//   // condition STOP
//   pinMode(I2C_SDA, OUTPUT);
//   digitalWrite(I2C_SDA, LOW);  delayMicroseconds(5);
//   digitalWrite(I2C_SDA, HIGH); delayMicroseconds(5);
// }


void setup() {
  
  Serial.begin(115200);// init 
  delay(3000);
  // i2cRecover();
  initNetwork();
  Wire.begin(I2C_SDA,I2C_SCL, I2C_FREQ); // on connect le branché en GIO1 et GIO2
  Serial.printf("ETATS CAPTEUR :");
  gestureOK = Gesture::init(); // On initiatile le capteur . vrai si il est la faux sinon
  Serial.printf("Gesture: %s\n", gestureOK ? "OK" : "ABSENT"); 
  screenOK = Screen::init();
  Serial.printf("Screen: %s\n", screenOK ? "OK" : "ABSENT"); 
  lightOK = Light::init() ; 
  Serial.printf("BH1750: %s\n", lightOK ? "OK" : "ABSENT"); 
  poweroK = Power::init();
  Serial.printf("INA219 : %s\n", poweroK ?  "OK" : "ABSENT" );
  Lampes::init();
}
void loop()
{
  updateNetwork();
  // Lecture du PAJ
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
// Lecture du BH1750
  static uint32_t lastLux = 0;
  if (lightOK && millis() - lastLux >= 500) {   // lux toutes les 500 ms
    lastLux = millis();
    Light::update();
    Serial.printf("Lux: %.1f\n", data.lux);
  }
  // Lecture capteur INA219
  static uint32_t lastEnergy = 0;
  if (poweroK && millis() - lastEnergy >= 500) {
    lastEnergy = millis();
    Power::update();
    Serial.printf("Energy: %.2f V  %.1f mA  %.1f mW\n",
                  data.Voltage, data.Current, data.Power);
  }
// Control realise le changement de l'etat du syteme en foncton des donnnées capteur
  // Control::update(data, cmd); 
// Lampes realise une action en fonction de l'etat du systemes
  // Lampes::update(cmd);
// affichage ecran de L'esp32
  Screen::draw(data);
}
////////////////////// TEST ECRAN /////////////////////
