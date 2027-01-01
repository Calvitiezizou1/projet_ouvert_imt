#pragma once
#include <Arduino.h>

enum class Mode {
    AUTO,
    MANUAL
};
enum class ShutterMotion {
    STOPPED,
    UP,
    DOWN
};

struct HouseState {

    // Mode de fonctionnement
    Mode mode = Mode::AUTO;

    // Mesures des capteurs
    float lux = 0.0f;
    float voltage = 0.0f;
    float current = 0.0f;
    float power = 0.0f;
    String Gesture = "-";
    // Consignes des actionneurs

    bool Lumiere = false;
    int Volets = 0;
    int shutterTarget = 0; 
    ShutterMotion shutterMotion = ShutterMotion::STOPPED;

};

extern HouseState house;