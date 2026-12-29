#pragma once

#define I2C_SDA 1
#define I2C_SCL 2
#define I2C_FREQ 100000

// Écran ST7789 172x320 (câblé sur la carte)
#define LCD_MOSI 6
#define LCD_SCLK 7
#define LCD_CS   14
#define LCD_DC   15
#define LCD_RST  21
#define LCD_BL   22

// On peux brancher une led en serie du PIN GPIO5 qui permettra de l'allumer avec un geste ou une luminosité seuil
#define PIN_LAMP 5