
#include "shutters.h"
#include "../state/state.h"
#include <Arduino.h>

namespace Shutters {

    // Duree d'une ouverture complete : 10 secondes
    static constexpr float TRAVEL_TIME_MS = 10000.0f;

    static float position = 0.0f;
    static unsigned long lastUpdate = 0;

    void init() {

        position = house.Volets;
        lastUpdate = millis();

        house.shutterMotion = ShutterMotion::STOPPED;
    }

    void stop() {

        house.shutterMotion = ShutterMotion::STOPPED;
        house.shutterTarget = house.Volets;

        // Ajouter ici l'arret physique du moteur

        Serial.println("[SHUTTER] STOP");
    }

    void setPosition(int target) {

        target = constrain(target, 0, 100);

        house.shutterTarget = target;
        lastUpdate = millis();

        if (target > position) {

            house.shutterMotion = ShutterMotion::UP;

            // Commander le moteur vers le haut
        }
        else if (target < position) {

            house.shutterMotion = ShutterMotion::DOWN;

            // Commander le moteur vers le bas
        }
        else {
            stop();
        }
    }

    void up() {
        setPosition(100);
    }

    void down() {
        setPosition(0);
    }

    void update() {

        unsigned long now = millis();
        unsigned long dt = now - lastUpdate;

        lastUpdate = now;

        if (house.shutterMotion ==
            ShutterMotion::STOPPED) {
            return;
        }

        float delta = 100.0f * dt / TRAVEL_TIME_MS;

        if (house.shutterMotion == ShutterMotion::UP) {

            position += delta;

            if (position >= house.shutterTarget) {

                position = house.shutterTarget;
                house.Volets = round(position);

                stop();
                return;
            }
        }

        else if (house.shutterMotion ==
                 ShutterMotion::DOWN) {

            position -= delta;

            if (position <= house.shutterTarget) {

                position = house.shutterTarget;
                house.Volets = round(position);

                stop();
                return;
            }
        }

        position = constrain(position, 0.0f, 100.0f);

        house.Volets = round(position);
    }
}
