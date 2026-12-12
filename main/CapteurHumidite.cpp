/*
  Nom      : EL OUAHABI Mohammed
  Fichier  : CapteurHumidite.cpp
  Fonction : calcul humidite
*/
#include "Arduino.h"
#include <math.h>
#include "CapteurHumidite.h"

CapteurHumidite::CapteurHumidite(int analog_input)
{ _analog_input = analog_input; }

void CapteurHumidite::attach_port(int analog_input)
{ _analog_input = analog_input; }

float CapteurHumidite::lireTension()
{
  return analogRead(_analog_input) * 5.0f / 1023.0f;
}

float CapteurHumidite::lireHumidite()
{
  // loi exponentielle obtenue a partir des donnees du capteur (MATLAB)
  float H = 7.3014e3f * exp(-1.7104f * lireTension());
  if (H < 0)   H = 0;
  if (H > 100) H = 100;
  return H;
}
