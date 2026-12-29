#include <BH1750.h>
#include <Wire.h>
#include "bh1750.h"
#include "../data.h"
#include "../state/state.h"
BH1750 lightMeter;

namespace Light {
    bool init(){
        return lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE);
    }
    void update(){
        if(lightMeter.measurementReady()){
            data.lux = lightMeter.readLightLevel();
            house.lux = lightMeter.readLightLevel();
        }
    }
}
