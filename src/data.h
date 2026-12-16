#pragma once
#include <Arduino.h>

struct SensorData {
  int gesture = 0;            
  String gestureName = "-";
  float lux = -1; 
};

extern SensorData data;       // déclarée ici, définie dans main.cpp