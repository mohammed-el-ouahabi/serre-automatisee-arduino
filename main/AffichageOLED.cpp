/*
  Nom      : EL OUAHABI Mohammed
  Fichier  : AffichageOLED.cpp
  Fonction : affichage donnees
*/
#include "Arduino.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "AffichageOLED.h"

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void initOLED()
{
  Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();
}

void oledPrint(float Te, float Ti, float H, int C)
{
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.print("Te:"); display.print(Te, 1);
  display.print(" Ti:"); display.print(Ti, 1);

  display.setCursor(0, 12);
  display.print("Hum:"); display.print(H, 0);
  display.print("% C:"); display.print(C);

  display.display();
}
