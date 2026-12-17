#pragma once
#include <Arduino.h>

struct SensorData {
  int gesture = 0;            
  String gestureName = "-";
  float lux = -1; 

  float Voltage = -1;
  float Current = 0;
  float Power   = 0 ;
};
struct Commands{
  bool lampOn =false;
  bool VoletsUp = false ; 
};

extern SensorData data;      
extern Commands   cmd;