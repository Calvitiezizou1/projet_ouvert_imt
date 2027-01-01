
#include "sens0315.h"
#include "../data.h"
#include "../state/state.h"
#include <DFRobot_PAJ7620U2.h>

namespace Gesture {

    static DFRobot_PAJ7620U2 paj;

    bool init() {

        if (paj.begin() != 0)
            return false;

        paj.setGestureHighRate(false);

        return true;
    }

    void update() {

        auto g = paj.getGesture();

        if (g == paj.eGestureNone)
            return;

        data.gesture = g;

        data.gestureName =
            paj.gestureDescription(g);

        data.newGesture = true;

        house.Gesture = data.gestureName;

        Serial.printf(
            "[PAJ] Geste : %s\n",
            data.gestureName.c_str()
        );
    }
}
