#include "Hardware.h"
#include "State.h"
#include "Display.h"
#include "Process.h"
#include "Input.h"
#include "temperature.h"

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

  calculatetemp();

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

  miganie();

  if (!nastroiactive) {
    if (lastnastroiactive != nastroiactive){
      drawStaticElements();
      lastnastroiactive = nastroiactive;
    }

    if (lastSospechka != sospechka){
      if (sospechka) {
      display.drawRect(84, 300, 70, 20, ILI9341_RED);
      digitalWrite(7,LOW);
      } else {
      display.drawRect(84, 300, 70, 20, ILI9341_WHITE);
      digitalWrite(7,HIGH); //вынести в main
      }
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