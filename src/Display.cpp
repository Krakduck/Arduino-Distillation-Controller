#include "Display.h"
#include "Hardware.h"
#include "State.h"

unsigned long timerotbortela =0;
unsigned long timerotborgol = 0;
static unsigned long startTimeotboratela = 0;
static unsigned long startTimeotboragol = 0;
bool vodaVkluchena = false; 

void otrisovkavoda() {
    // Если вода ВКЛЮЧЕНА и температура превысила максимум - ВЫКЛЮЧАЕМ
    if ((vodaVkluchena && celsiusverh > maxzmeitemp) || (!voda)) {
        // Выключаем воду
        display.drawLine(125, 30, 111, 50, ILI9341_WHITE);//змеевик
        display.drawLine(125, 35, 115, 50, ILI9341_WHITE);
        display.drawLine(111, 50, 125, 75, ILI9341_WHITE);
        display.drawLine(115, 50, 125, 70, ILI9341_WHITE);
        display.drawRect(125, 30, 10, 5, ILI9341_WHITE);
        display.drawRect(125, 70, 10, 5, ILI9341_WHITE);
        digitalWrite(6, HIGH);
        
        vodaVkluchena = false; // сбрасываем флаг
    }
    // Если вода ВЫКЛЮЧЕНА и условия для включения выполнены - ВКЛЮЧАЕМ
    else if (!vodaVkluchena && celsiuscube >= maxcube && celsiusverh < 35 && voda) {
        // Включаем воду
        display.drawLine(125, 30, 111, 50, ILI9341_BLUE);//змеевик
        display.drawLine(125, 35, 115, 50, ILI9341_BLUE);
        display.drawLine(111, 50, 125, 75, ILI9341_BLUE);
        display.drawLine(115, 50, 125, 70, ILI9341_BLUE);
        display.drawRect(125, 30, 10, 5, ILI9341_BLUE);
        display.drawRect(125, 70, 10, 5, ILI9341_BLUE);
        digitalWrite(6, LOW);
        
        vodaVkluchena = true; // устанавливаем флаг
    }
    // Если вода УЖЕ ВКЛЮЧЕНА - просто поддерживаем состояние
    //else if (vodaVkluchena) {
    //    display.drawLine(125, 30, 111, 50, ILI9341_BLUE);
    //    display.drawLine(125, 35, 115, 50, ILI9341_BLUE);
    //    display.drawLine(111, 50, 125, 75, ILI9341_BLUE);
    //    display.drawLine(115, 50, 125, 70, ILI9341_BLUE);
    //    display.drawRect(125, 30, 10, 5, ILI9341_BLUE);
    //    display.drawRect(125, 70, 10, 5, ILI9341_BLUE);
    //    digitalWrite(6, LOW);
    //}
    // Во всех остальных случаях - вода выключена
    else {
        display.drawLine(125, 30, 111, 50, ILI9341_WHITE);
        display.drawLine(125, 35, 115, 50, ILI9341_WHITE);
        display.drawLine(111, 50, 125, 75, ILI9341_WHITE);
        display.drawLine(115, 50, 125, 70, ILI9341_WHITE);
        display.drawRect(125, 30, 10, 5, ILI9341_WHITE);
        display.drawRect(125, 70, 10, 5, ILI9341_WHITE);
        digitalWrite(6, HIGH);
    }
}

void gradusnik() {
  display.fillRect(0, 121, 70, 15, ILI9341_BLACK);
  display.setCursor(0, 121);
  display.setTextColor(ILI9341_GREEN);
  display.setTextSize(2);
  display.println(celsiusgradusnik);
}

void cube() {
  display.fillRect(90, 278, 69, 15, ILI9341_BLACK);
  display.setCursor(90, 278);
  display.setTextSize(2);
  display.println(celsiuscube);
  if (celsiuscube > 75) {
    display.setTextColor(ILI9341_RED);
  }
  else {
    display.setTextColor(ILI9341_GREEN);
  }
}

void vodaverh() {
  display.fillRect(155, 30, 70, 15, ILI9341_BLACK);
  display.setCursor(155, 30);
  display.setTextColor(ILI9341_GREEN);
  display.setTextSize(2);
  display.println(celsiusverh);
}

void vivodpokazanigolov(){
  display.fillRect(0,31,91,30,ILI9341_BLACK);
  if (startTimeotboragol == 0) {
  startTimeotboragol = millis();
  }
  timerotborgol = millis() - startTimeotboragol;
  display.setCursor(0,31);
  display.setTextColor(ILI9341_GREEN);
  display.setTextSize(2);
  display.print("goL ");
  display.print(timerotborgol/3600000);
  display.print(":");
  display.println(timerotborgol/60000);
  display.fillRect(0,62,91,30,ILI9341_BLACK);
  display.setCursor(0,62);
  display.setTextColor(ILI9341_GREEN);
  display.setTextSize(2);
  display.print("otb%:");
  display.println(procentotbor/30);
}

void vivodpokazanitela(){
  display.fillRect(0,0,91,30,ILI9341_BLACK);
  if (startTimeotboratela == 0) {
  startTimeotboratela = millis();
  }
  timerotbortela = millis() - startTimeotboratela;
  display.setCursor(0,0);
  display.setTextColor(ILI9341_GREEN);
  display.setTextSize(2);
  display.println(glavtemp);
  display.print("teL ");
  display.print(timerotbortela/3600000);
  display.print(":");
  display.println(timerotbortela/60000);
  display.fillRect(0,62,91,30,ILI9341_BLACK);
  display.setCursor(0,62);
  display.setTextColor(ILI9341_GREEN);
  display.setTextSize(2);
  display.print("otb%:");
  display.println(procentotbor/30);
}

void pechka() {
    if (sospechka) {
      display.drawRect(84, 300, 70, 20, ILI9341_RED);
      digitalWrite(7,LOW);
    } else {
      display.drawRect(84, 300, 70, 20, ILI9341_WHITE);
      digitalWrite(7,HIGH); //вынести в main
    }
}

void nastroiky(int pozicia) {
  display.fillScreen(ILI9341_BLACK);
  if (pozicia != lastPosition ) {
    display.fillScreen(ILI9341_BLACK);
    if (pozicia == 0) {
      display.fillRect(0, 0, 240, 53, ILI9341_WHITE);
      display.setTextColor(ILI9341_BLACK);
      display.setCursor(5, 0);
      display.setTextSize(2);
      display.print("t ohlajdenie:");
      display.println(maxzmeitemp);
    } else {
      display.fillRect(0, 0, 240, 53, ILI9341_BLACK);
      display.setTextColor(ILI9341_WHITE);
      display.setCursor(5, 0);
      display.print("t ohlajdenie:");
      display.println(maxzmeitemp);
    }

    if (pozicia == 1) {
      display.fillRect(0, 53, 240, 106, ILI9341_WHITE);
      display.setTextColor(ILI9341_BLACK);
      display.setCursor(5, 53);
      display.setTextSize(2);
      display.print("t otbora:");
      display.println(maxgradusnik);
    } else {
      display.fillRect(0, 53, 240, 106, ILI9341_BLACK);
      display.setTextColor(ILI9341_WHITE);
      display.setCursor(5, 53);
      display.setTextSize(2);
      display.print("t otbora:");
      display.println(maxgradusnik);
    }

    if (pozicia == 2) {
      display.fillRect(0, 106, 240, 159, ILI9341_WHITE);
      display.setTextColor(ILI9341_BLACK);
      display.setCursor(5, 106);
      display.setTextSize(2);
      display.print("t cube:");
      display.println(maxcube);
    } else {
      display.fillRect(0, 106, 240, 159, ILI9341_BLACK);
      display.setTextColor(ILI9341_WHITE);
      display.setCursor(5, 106);
      display.setTextSize(2);
      display.print("t cube:");
      display.println(maxcube);    
      }

    if (pozicia == 3) {
      display.fillRect(0, 159, 240, 212, ILI9341_WHITE);
      display.setTextColor(ILI9341_BLACK);
      display.setCursor(5, 159);
      display.setTextSize(2);
      display.print("delta t:");
      display.println(deltat);
    } else {
      display.fillRect(0, 159, 240, 212, ILI9341_BLACK);
      display.setTextColor(ILI9341_WHITE);
      display.setCursor(5, 159);
      display.setTextSize(2);
      display.print("delta t:");
      display.println(deltat);
    }

    if (pozicia == 4) {
      display.fillRect(0, 212, 240, 265, ILI9341_WHITE);
      display.setTextColor(ILI9341_BLACK);
      display.setCursor(5, 212);
      display.setTextSize(2);
      display.print("time otbora G:");
      display.println(timeotbora);
    } else {
      display.fillRect(0, 212, 240, 265, ILI9341_BLACK);
      display.setTextColor(ILI9341_WHITE);
      display.setCursor(5, 212);
      display.setTextSize(2);
      display.print("time otbora G:");
      display.println(timeotbora);
    }

    if (pozicia == 5) {
      display.fillRect(0, 265, 240, 320, ILI9341_WHITE);
      display.setTextColor(ILI9341_BLACK);
      display.setCursor(5, 265);
      display.setTextSize(2);
      display.print("time stabil:");
      display.println(timestabilization);
    } else {
      display.fillRect(0, 265, 240, 320, ILI9341_BLACK);
      display.setTextColor(ILI9341_WHITE);
      display.setCursor(5, 265);
      display.setTextSize(2);
      display.print("time stabil:");
      display.println(timestabilization);
    }
    lastPosition = pozicia;
  }
}

void drawStaticElements() {
  display.drawRect(85, 250, 70, 45, ILI9341_WHITE);
  display.drawRect(84, 249, 71, 45, ILI9341_WHITE);
  display.drawRect(111, 10, 15, 240, ILI9341_WHITE);
  display.drawRect(86, 125, 25, 5, ILI9341_WHITE);
  display.drawRect(76, 124, 10, 7, ILI9341_WHITE); 
}

void drawOtbor(){
  if (procentotbor > 0 && durationactive){
    display.drawRect(126, 110, 12, 5, ILI9341_RED);
    display.drawRect(138, 110, 5, 40, ILI9341_RED);
  }
  else{
    display.drawRect(126, 110, 12, 5, ILI9341_WHITE);
    display.drawRect(138, 110, 5, 40, ILI9341_WHITE);
  }
}
