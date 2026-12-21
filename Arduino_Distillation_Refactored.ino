#include "Hardware.h"
#include "State.h"
#include "Display.h"
#include "Process.h"
#include "Input.h"

void setup() {
  display.begin();
  display.setRotation(0);  // Ориентация экрана
  display.fillScreen(ILI9341_BLACK);
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  pinMode(A2, INPUT);
  pinMode(45, INPUT);
  pinMode(3,INPUT);
  Serial.begin(9600);
  pinMode(7,OUTPUT);
  pinMode(6,OUTPUT);
  pinMode(5,OUTPUT);
}

void loop() {
  char customKey = customKeypad.getKey();
  if (customKey) {
    int number = customKey - '0';
    Serial.println(customKey);
    vvodogranichenia(customKey);
    if (number == 17) {
      position --;
    }
    if (number == 18) {
      position++;
    }
    if (number == 20) {
      display.fillScreen(ILI9341_BLACK);
      nastroiactive = !nastroiactive;
    }
    if (number == 19) {
      sospechka = !sospechka; 
      countpechka++;////////////
    }
  }

  int sum = 0;
  int sum1 = 0;
  int sum2 = 0;

  for(int i = 0; i < 50; i++) {
    sum += analogRead(A0);
    sum1 += analogRead(A1);
    sum2+= analogRead(A2);
  }

  float noroundcelsiusgradusnik = 1.0/(1.0/298.15 + 1.0/3950.0 * log((100000.0 * (sum / 50) / (1023.0 - (sum / 50)))/100000.0)) - 273.50; //268.50
  celsiusgradusnik = round(noroundcelsiusgradusnik*10)/10.0;

  float noroundcelsiuscube = 1.0/(1.0/298.15 + 1.0/3950.0 * log((100000.0 * (sum1 / 50) / (1023.0 - (sum1 / 50)))/100000.0)) - 272.50;
  celsiuscube = round(noroundcelsiuscube*10)/10.0;

  float noroundcelsiusverh = 1.0/(1.0/298.15 + 1.0/3950.0 * log((100000.0 * (sum2 / 50) / (1023.0 - (sum2 / 50)))/100000.0)) - 272.50;
  celsiusverh = round(noroundcelsiusverh*10)/10.0;

  int knopka = digitalRead(45);

  //if (celsiusverh > maxzmeitemp ) {//maxzmeitemp
    //sospechka = false; //если температура воды вверху больше сорока, то отключить печку
  //}

  // Сброс разрешения на новый цикл для отсчета при падении температуры ниже 70
  if (celsiusgradusnik < maxgradusnik) {
    allowNewCycle = true;
  }

  //digitalWrite(5,HIGH);

  if (position > 5) {
    position = 0;
  }

  if (position < 0) {
    position = 5;
  }

  if (glavtemp > glavtempsravnenie){
    Serial.println("отбор выключен");
  }

  if(procentotbor == 0 || celsiuscube == 100 || celsiusverh > maxzmeitemp||flagotkl){
    sospechka = false;
    voda = false;
    durationactive = false;
  }

  //Serial.println(countpechka%2);
  //Serial.println(countpechka);
  miganie();
  if (!nastroiactive) {
    gradusnik();
    cube();
    vodaverh();
    drawStaticElements();
    pechka();
    otrisovkavoda();
    drawOtbor();
  }
  else {
    nastroiky(position);
  }
}
