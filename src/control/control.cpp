
#include "control.h"
#include "../state/state.h"
#include "../actionneurs/shutters.h"
#include <DFRobot_PAJ7620U2.h>

namespace Control {

    static void handleGesture(SensorData& d) {

        if (!d.newGesture)
            return;

        // Consommer l'evenement une seule fois
        d.newGesture = false;

        switch (d.gesture) {

            case DFRobot_PAJ7620U2::eGestureRight:

                house.mode = Mode::MANUAL;
                house.Lumiere = true;

                break;


            case DFRobot_PAJ7620U2::eGestureLeft:

                house.mode = Mode::MANUAL;
                house.Lumiere = false;

                break;


            case DFRobot_PAJ7620U2::eGestureUp:

                house.mode = Mode::MANUAL;

                if (house.shutterMotion !=
                    ShutterMotion::STOPPED) {

                    Shutters::stop();

                } else {

                    Shutters::up();
                }

                break;


            case DFRobot_PAJ7620U2::eGestureDown:

                house.mode = Mode::MANUAL;

                if (house.shutterMotion !=
                    ShutterMotion::STOPPED) {

                    Shutters::stop();

                } else {

                    Shutters::down();
                }

                break;


            default:
                break;
        }
    }


    static void automaticControl(
        const SensorData& d
    ) {
        const int th_down = 100;
        const int th_up= 150 ; 
        if (d.lux > th_up && house.Lumiere == true){
            house.Lumiere = false ;
            Serial.println( house.Lumiere);
        }
        if (d.lux <th_down && house.Lumiere == false){
            house.Lumiere = true;
            Serial.println( house.Lumiere);
        }

            // Futurs algorithmes automatiques :
            //
            // - Regulation de la luminosite
            // - Optimisation energetique
            // - Gestion automatique des volets
    }


    void update(SensorData& d) {

        handleGesture(d);

        if (house.mode == Mode::AUTO) {

            automaticControl(d);
        }
    }
}
