#include "temperature.h"
#include "State.h"
#include <math.h>
#include <Arduino.h>

void calculatetemp(){
    unsigned int sum = 0;
    unsigned int sum1 = 0;
    unsigned int sum2 = 0;
    
    for(int i = 0; i < 50; i++) {
      sum += analogRead(A0);
      sum1 += analogRead(A1);
      sum2+= analogRead(A2);
    }   
    
    float noroundcelsiusgradusnik = 1.0/(1.0/298.15 + 1.0/3950.0 * log((100000.0 * (sum / 50) / (1023.0 - (sum / 50)))/100000.0)) - 273.50;
    celsiusgradusnik = round(noroundcelsiusgradusnik*10)/10.0;

    float noroundcelsiuscube = 1.0/(1.0/298.15 + 1.0/3950.0 * log((100000.0 * (sum1 / 50) / (1023.0 - (sum1 / 50)))/100000.0)) - 272.50;
    celsiuscube = round(noroundcelsiuscube*10)/10.0;

    float noroundcelsiusverh = 1.0/(1.0/298.15 + 1.0/3950.0 * log((100000.0 * (sum2 / 50) / (1023.0 - (sum2 / 50)))/100000.0)) - 272.50;
    celsiusverh = round(noroundcelsiusverh*10)/10.0;
}