/*
  Nom      : EL OUAHABI Mohammed
  Fichier  : AffichageOLED.h
  Fonction : affichage OLED
*/
#ifndef OLED_DISPLAY_h
#define OLED_DISPLAY_h

#include "Arduino.h"

void initOLED();
void oledPrint(float Te, float Ti, float H, int C);

#endif
