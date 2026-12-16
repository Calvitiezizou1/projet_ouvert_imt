#include "sens0315.h"
#include "../data.h"
#include <DFRobot_PAJ7620U2.h>

namespace Gesture { 
    static DFRobot_PAJ7620U2 paj;
    bool init(){
        if (paj.begin() !=0) return false ; 
        paj.setGestureHighRate(false) ;
        return true; 
    }
    void update(){ 
        DFRobot_PAJ7620U2::eGesture_t g = paj.getGesture();
        if(g != paj.eGestureNone ){
            String gestureName = paj.gestureDescription(g);
            data.gesture = g;
            data.gestureName = gestureName ;
        }
    }
}

