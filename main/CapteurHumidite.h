/*
  Nom      : EL OUAHABI Mohammed
  Fichier  : CapteurHumidite.h
  Fonction : capteur d'humidite
*/
#ifndef HUMIDITE_SENSOR_h
#define HUMIDITE_SENSOR_h

#include "Arduino.h"

class CapteurHumidite
{
  public:
    CapteurHumidite(int analog_input);
    void attach_port(int analog_input);
    float lireTension();
    float lireHumidite();

  private:
    int _analog_input;
};

#endif
