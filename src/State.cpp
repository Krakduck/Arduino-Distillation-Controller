#include "State.h"

bool sospechka = false;
bool durationactive = false;
bool allowNewCycle = true; 
uint16_t maxzmeitemp = 200; //возможна ошибка (при uint8_t), ведь в input в эту переменную мы кладем unsugned int vvod (16 бит), хотя логически такого не будет, но технически программа позволяет такое сделать
uint16_t maxgradusnik = 200;
bool nastroiactive = false;
uint16_t position = 0;
float celsiusgradusnik;
float celsiuscube;
float celsiusverh;
uint16_t maxcube =200;
bool lastSospechka = false;
uint16_t lastPosition = -1;
unsigned int procentotbor = 200; 
bool voda = true;
float deltat=0;
unsigned int timeotbora =0; //в минутах
unsigned int timestabilization = 0; // в минутах
bool flagotkl = false;