/*
  Nom      : EL OUAHABI Mohammed
  Fichier  : LM35.cpp
  Fonction : lecture temperature
*/
#include "Arduino.h"
#include "LM35.h"

const float loc_quantum  = 0.0048828125;   // 5 V / 1024
const float V_to_celsius = 0.01;           // 10 mV par degre

LM35::LM35(int analog_input) { _analog_input = analog_input; }

void LM35::attach_port(int) {}

int LM35::getTemp_bin()
{
  return analogRead(_analog_input);
}

float LM35::getTemp_Volt()
{
  return analogRead(_analog_input) * loc_quantum;
}

float LM35::getTemp_Degree(int unit)
{
  float cel = analogRead(_analog_input) * loc_quantum / V_to_celsius;
  switch (unit)
  {
    case 1:  return cel * 1.8f + 32.0f;   // Fahrenheit
    case 2:  return cel + 273.15f;        // Kelvin
    default: return cel;                  // Celsius
  }
}
