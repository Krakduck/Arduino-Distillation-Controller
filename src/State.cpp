#include "State.h"

bool sospechka = false;
bool durationactive = false;
bool allowNewCycle = true; 
uint8_t maxzmeitemp = 200;
uint8_t maxgradusnik = 200;
bool nastroiactive = false;
uint8_t position = 0;
float celsiusgradusnik;
float celsiuscube;
float celsiusverh;
uint8_t maxcube =200;
bool lastSospechka = false;
int lastPosition = -1;
unsigned int procentotbor = 200; 
bool voda = true;
float deltat=0;
unsigned long timeotbora =0;
unsigned long timestabilization = 0;
bool flagotkl = false;