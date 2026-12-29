# ESP32-C6 – Capteurs I2C & écran

Projet embarqué sur **Waveshare ESP32-C6-LCD-1.47** : lecture de plusieurs capteurs I2C et affichage des données sur l'écran intégré.

Premier capteur intégré : **DFRobot SEN0315** (PAJ7620U2), reconnaissance de gestes 3D.

## Matériel

| Élément | Détail |
|---|---|
| Carte | Waveshare ESP32-C6-LCD-1.47 (4 Mo flash) |
| Bus I2C | SDA = GPIO 1, SCL = O 2 (3,3 V) |
| Capteur gestes | SEN0315 / PAJ7620U2 – adresse `0x73` | SDA : D, SCL : C
| Capteur temperature | BH1750 – adresse `jsp` |
| Capteur power | INA219 – adresse `0x40` (voir [tableau](#adresse_ina219)) |

[documentation  pour perso l'ecran](https://github.com/moononournation/Arduino_GFX/tree/master)
[documentation cvode capteur BH1750](https://github.com/claws/BH1750)
[doc code pour capteur power ina226](https://github.com/adafruit/Adafruit_INA219/blob/master/Adafruit_INA219.h)
[Datasheet INA219](https://www.ti.com/lit/ds/symlink/ina219.pdf)
[Datasheet]()
<!-- ## Arborescence (a update)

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
``` -->
## Montages
 ![Montage V1 : permet d'alllumer une DEL si geste ou Lux. + lecteur capteur INA219 sur HW131](imgs/IMG_2251.png)
 ![PCB](imgs/Screenshot%202026-12-27%20at%2011.00.29 AM.png)
## Architecture

- Chaque capteur est un module (`.h` + `.cpp`) dans son `namespace`, avec `init()` et `update()`.
- Les mesures sont écrites dans une struct commune `SensorData data`.
- Les action sont ecrites dans une strcut commmune `Commands cmd`
- `main.cpp` initialise le bus I2C une seule fois, cadence les lectures avec `millis()`  appelle `Lampes:updates` \& `Screen::draw(data)`.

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

## Suite 

1. KPI1 : 
Connecter et mesurer la prod d'energie de la maison : 
Un INA219 par source : solaire, éolienne, batterie, et éventuellement un pour la consommation de l'ampoule. Ils partagent le même bus I2C. Pour leur donner des adresses différentes (0x40, 0x41, 0x44, 0x45), il faut souder les pastilles A0/A1 de chaque module.
Realiser un pont de soudure entre A0/A1 et VCC pourr modifier l'adress :

<a id="Adresse_INA219"></a>

| A1 | A0 | Adresse |
|----|----|-----------|
| GND| GND | 0x41 (defaut)|
| GND| VCC | 0x41 |
| VCC| GND | 0x44|
| VCC| VCC | 0x45| 

Sur l'écran, un tableau de bord avec la puissance de chaque source, la consommation et le niveau de batterie.
Livrable : on voit en direct ce que produit chaque source.

2. KPI2:
Une machine à états pour choisir la source : solaire si suffisant, sinon éolienne, sinon batterie, sinon délestage.
Une hystérésis sur les seuils, pour éviter que le système bascule sans arrêt entre deux sources.
L'éclairage automatique avec le BH1750 (lumière seulement s'il fait sombre), plus une commande manuelle par gestes qui passe en priorité.
Livrable : la maison bascule seule. Tu le démontres en cachant le panneau solaire.

3. KPI3: 
Gradation de l'ampoule en PWM selon la batterie : sobriété plutôt que tout ou rien.
Une petite page web hébergée par l'ESP en Wi-Fi, pour voir les données sur un téléphone. C'est plus simple que MQTT et très démonstratif.
Livrable : un bilan chiffré, par exemple « en mode sobre, la batterie tient X h de plus ».

