#pragma once
#include <Arduino.h>

struct SensorData {
  int gesture = 0;            
  String gestureName = "-";
  float lux = -1; 

  bool newGesture  = false ;

  float Voltage = -1;
  float Current = 0;
  float Power   = 0 ;
};


extern SensorData data;      
