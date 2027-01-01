
#include "lamps.h"
#include "config.h"
#include "../state/state.h"

namespace Lampes {

    bool init() {

        pinMode(PIN_LAMP, OUTPUT);

        digitalWrite(PIN_LAMP, LOW);

        return true;
    }

    void update() {

        static bool prev = false;

        if (house.Lumiere == prev)
            return;

        prev = house.Lumiere;

        digitalWrite(
            PIN_LAMP,
            house.Lumiere ? HIGH : LOW
        );

        Serial.printf(
            "Lampe: %s\n",
            house.Lumiere ? "ON" : "OFF"
        );
    }
}
