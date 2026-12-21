#include "State.h"

bool sospechka = false;
bool otchet = false;
float glavtemp = 10000;
float glavtempsravnenie =10000;
bool ledsos = false;
bool durationactive = false;
unsigned long time;
unsigned long ledstart = 0;  // Добавляем инициализацию
bool allowNewCycle = true; // Разрешение на новый цикл
int maxzmeitemp = 200;
int vvod;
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
unsigned long timerotbortela =0;
unsigned long startTimeotboratela = 0;
unsigned long timerotborgol = 0;
unsigned long startTimeotboragol = 0;
bool vodaVkluchena = false; // глобальная переменная-флаг
int countpechka = 0;
bool flagotkl = false;
