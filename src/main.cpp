#include "Hardware.h"
#include "State.h"
#include "Display.h"
#include "Process.h"
#include "Input.h"

bool lastnastroiactive = true;
unsigned int lastprocentotbor = 0;
bool lastdurationacive = true;

void setup() {
  display.begin();
  display.setRotation(0);
  display.fillScreen(ILI9341_BLACK);
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  pinMode(A2, INPUT);
  pinMode(3,INPUT);
  Serial.begin(9600);
  pinMode(7,OUTPUT);
  pinMode(6,OUTPUT);
  pinMode(5,OUTPUT);
}

void loop() {
  char customKey = customKeypad.getKey();
  if (customKey) {
    vvodogranichenia(customKey);
  }

  int sum = 0;
  int sum1 = 0;
  int sum2 = 0;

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

  if (celsiusgradusnik < maxgradusnik) {
    allowNewCycle = true;
  }

  if (position > 5) {
    position = 0;
  }

  if (position < 0) {
    position = 5;
  }

  if(procentotbor == 0 || celsiuscube == 100 || celsiusverh > maxzmeitemp||flagotkl){
    sospechka = false;
    voda = false;
    durationactive = false;
  }

  if( celsiusgradusnik>=maxgradusnik){
    miganie();
  }

  if (!nastroiactive) {
    if (lastnastroiactive != nastroiactive){
      drawStaticElements();
      lastnastroiactive = nastroiactive;
    }

    if (lastSospechka != sospechka){
      pechka();
      lastSospechka = sospechka;
    }

    if (lastprocentotbor != procentotbor || lastdurationacive != durationactive){
      drawOtbor();
      lastprocentotbor = procentotbor;
      lastdurationacive = durationactive;
    }

    gradusnik();
    cube();
    vodaverh();
    otrisovkavoda();
  }
  else {
    if (position != lastPosition ) {
      nastroiky(position);
      lastPosition = position;
    }
  }
}