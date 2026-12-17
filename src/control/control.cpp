#include "control.h"

namespace Control{
    void update(const SensorData& d, Commands& c){
        if (d.gestureName == "Up")   c.lampOn = true;
        if (d.gestureName == "Down") c.lampOn = false;
    }

}