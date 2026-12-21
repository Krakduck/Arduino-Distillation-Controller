#include "Process.h"
#include "Hardware.h"
#include "State.h"
#include "Display.h"

void miganie() {
  // Логика активации мигания
  if (celsiusgradusnik >= maxgradusnik && !otchet && !durationactive && allowNewCycle) { //70 vmesto 35
    otchet = true;
    time = millis();
    Serial.println("Начало ожидания 20м"); 
    display.fillRect(0,47,91,30,ILI9341_BLACK);
    display.setCursor(0,47);
    display.setTextColor(ILI9341_GREEN);
    display.setTextSize(2);
    display.print("stab:");
    display.println((millis() - time)/60000);//////////////////////////
  }
  // Активация через 500мс
  if (otchet && (millis() - time >= timestabilization*60000) && !durationactive) {  //таймер на 20 минут (1200000)
    otchet = false;
    durationactive = true;
    ledsos = true;
    ledstart = millis();
    digitalWrite(5, LOW);
    allowNewCycle = false;
    Serial.println("Начало мигания");  
    //display.fillRect(0,62,91,30,ILI9341_BLACK);
    //display.setCursor(0,62);
    //display.setTextColor(ILI9341_GREEN);
    //display.setTextSize(2);
    //display.print("otb%:");
    //display.println(procentotbor/30);////////////////////////////////////////////////
  }
  // Логика мигания
  if (durationactive) {
    if (millis() - ledstart >= 172800000) { // 2 дня
        durationactive = false;
        digitalWrite(5, HIGH);
        Serial.println("Конец мигания");
    } 
    else {
        static bool processPaused = false;
        static unsigned long pauseStartTime = 0;
        static unsigned long tempOkTime = 0;
        static bool waitingForStableTemp = false;
        
        if (processPaused) {
            // Процесс на паузе - мигаем с фиксированной частотой
            unsigned long cycleTime = (millis() - pauseStartTime) % 1000;
            digitalWrite(5, (cycleTime < 0) ? LOW : HIGH);
            
            // Проверяем 20-минутный таймер паузы
            if (millis() - pauseStartTime >= 1200000) { // 20 минут
                flagotkl = true;
                processPaused = false;
                waitingForStableTemp = false;
                Serial.println("Пауза завершена по времени (20 минут)");
            }
            
            // Проверяем восстановление температуры
            if (celsiusgradusnik <= glavtemp) {
                if (!waitingForStableTemp) {
                    // Первый раз температура упала - запускаем 5-секундный таймер
                    tempOkTime = millis();
                    waitingForStableTemp = true;
                    Serial.println("Температура восстановлена, ждем 5 секунд...");
                }
                else if (millis() - tempOkTime >= 5000) { // 5 секунд стабильной температуры
                    // Температура стабильно низкая 5 секунд - снимаем паузу
                    processPaused = false;
                    waitingForStableTemp = false;
                    Serial.println("Пауза снята - температура стабилизировалась");
                }
            }
            else {
                // Температура снова поднялась - сбрасываем 5-секундный таймер
                waitingForStableTemp = false;
            }
        }
        else if (millis() - ledstart <= (timeotbora * 60000)) { // время 95% отбора
            procentotbor = 150;//250
            unsigned long cycleTime = (millis() - ledstart) % 3000;//5000
            digitalWrite(5, (cycleTime < procentotbor) ? LOW : HIGH);
            Serial.print("отбор:");
            Serial.print(procentotbor);
            Serial.println("/5000");
            vivodpokazanigolov();
            glavtemp = celsiusgradusnik + deltat;
            procentotbor = 1500;//2500
        }
        else {
            vivodpokazanitela();
            unsigned long cycleTime = (millis() - ledstart) % 3000;//5000
            digitalWrite(5, (cycleTime < procentotbor) ? LOW : HIGH);
            Serial.print("отбор:");
            Serial.print(procentotbor);
            Serial.println("/3000");//5000
            
            if (celsiusgradusnik > glavtemp && !processPaused) {
                // Активируем паузу процесса
                pauseStartTime = millis();
                procentotbor = procentotbor - 150;//250
                processPaused = true;
                waitingForStableTemp = false;
                Serial.println("ПАУЗА: температура превышена!");
                Serial.println(glavtemp);
            }
        }
    }
}
}
