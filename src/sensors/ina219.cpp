#include <Arduino.h>
#include <WiFi.h>
#include "ina219.h"
#include "../data.h"
#include "../state/state.h"
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219;
namespace Power {
    bool init(){
        if(! ina219.begin()){return false;}
        return true;
    }

    void update(){ 
        float shuntvoltage = 0;
        float busvoltage = 0; 
        float current_mA = 0 ;
        float power_mW = 0 ;
        float loadvoltage =0 ;

        shuntvoltage = ina219.getShuntVoltage_mV();
        busvoltage = ina219.getBusVoltage_V();
        current_mA = ina219.getCurrent_mA();
        power_mW = ina219.getPower_mW();    
        loadvoltage = busvoltage + (shuntvoltage / 1000);
        
        data.Current = current_mA ;
        data.Power = power_mW;
        data.Voltage = loadvoltage; 
        
        house.current = current_mA;
        house.power = power_mW; 
        house.voltage  =loadvoltage; 
    }

}