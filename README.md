# ESP32-C6 – Capteurs I2C & écran

Projet embarqué sur **Waveshare ESP32-C6-LCD-1.47** : lecture de plusieurs capteurs I2C et affichage des données sur l'écran intégré (ST7789, 172×320).

Premier capteur intégré : **DFRobot SEN0315** (PAJ7620U2), reconnaissance de gestes 3D.

## Matériel

| Élément | Détail |
|---|---|
| Carte | Waveshare ESP32-C6-LCD-1.47 (4 Mo flash) |
| Écran | ST7789 172×320 – SPI (GPIO 6, 7, 14, 15, 21, 22) | perso ecran : 
| Bus I2C | SDA = GPIO 1, SCL = GPIO 2 (3,3 V) |
| Capteur gestes | SEN0315 / PAJ7620U2 – adresse `0x73` |
| Capteur temperature | BH1750 – adresse `jsp` |
| Capteur power | INA226 – adresse `jsp` |
[documentation pour perso l'ecran](https://github.com/moononournation/Arduino_GFX/tree/master)
[documentation capteur BH1750](https://github.com/claws/BH1750)
[doc pour capteur power ina226](https://github.com/RobTillaart/INA226)
## Arborescence

```
esp/
├── platformio.ini        # config carte, libs, flags USB
├── README.md
├── include/
│   └── config.h          # pins et constantes globales
└── src/
    ├── main.cpp          # setup/loop : appelle les modules
    ├── data.h            # struct SensorData partagée
    ├── sensors/
    │   ├── sens0315.h    # interface capteur de gestes
    │   ├── sens0315.cpp
    |   ├── bh1750.h
    |   └── bh1750.cpp
    └── display/
        ├── screen.h      # interface écran
        └── screen.cpp
```

## Architecture

- Chaque capteur est un module (`.h` + `.cpp`) dans son `namespace`, avec `init()` et `update()`.
- Les mesures sont écrites dans une struct commune `SensorData data`.
- `main.cpp` initialise le bus I2C une seule fois, cadence les lectures avec `millis()` et appelle `Screen::draw(data)`.

## Build & flash

Environnement : VS Code + PlatformIO (plateforme **pioarduino**, Arduino core 3.x).

1. **Build** : ✓
2. **Upload** : → (si échec : maintenir BOOT, appuyer RESET, relâcher BOOT)
3. Appuyer sur **RESET**, puis ouvrir le **Monitor** (115200 bauds) 
> Si bug faire **RESET** sur l'ESP

## Ajouter un capteur

1. Créer `src/sensors/<capteur>.h/.cpp` avec `init()` / `update()`
2. Ajouter ses champs dans `SensorData` (`data.h`)
3. Ajouter la lib dans `lib_deps` (`platformio.ini`)
4. Appeler `init()` dans `setup()` et `update()` dans `loop()`