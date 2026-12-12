/*
  Nom      : EL OUAHABI Mohammed
  Fichier  : LM35.h
  Fonction : capteur de temperature
*/
#ifndef LM35_TEMP_SENSOR_h
#define LM35_TEMP_SENSOR_h

#include "Arduino.h"

class LM35
{
  public:
    LM35(int analog_input);
    void attach_port(int analog_input);
    int getTemp_bin();
    float getTemp_Volt();
    float getTemp_Degree(int unit);

  private:
    int _analog_input;
};

#endif
