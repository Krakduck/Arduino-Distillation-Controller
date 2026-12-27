#include "State.h"

bool sospechka = false;
bool durationactive = false;
unsigned long ledstart = 0;  
bool allowNewCycle = true; 
int maxzmeitemp = 200;
int maxgradusnik = 200;
bool nastroiactive = false;
int position = 0;
float celsiusgradusnik;
float celsiuscube;
float celsiusverh;
int maxcube =200;
float lastCelsius = -1000, lastCelsius1 = -1000, lastCelsius2 = -1000, lastCelsius3 = -1000;
bool lastSospechka = false;
int lastPosition = -1;
int procentotbor = 200; 
bool voda = true;
float deltat=0;
int timeotbora =0;
int timestabilization = 0;
bool flagotkl = false;