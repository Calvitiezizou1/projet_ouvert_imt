#pragma once

enum class Mode {
    AUTO,
    MANUAL
};

struct HouseState {

    // Mode de fonctionnement
    Mode mode = Mode::AUTO;

    // Mesures des capteurs
    float lux = 0.0f;
    float voltage = 0.0f;
    float current = 0.0f;
    float power = 0.0f;

    // Consignes des actionneurs
    bool light = false;
    int shutter = 0;
};

extern HouseState house;