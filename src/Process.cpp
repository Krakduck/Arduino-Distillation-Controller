#include "Process.h"
#include "Hardware.h"
#include "State.h"
#include "Display.h"

float glavtemp = 10000;
unsigned long ledstart = 0; 
bool otchet = false;
unsigned long time = 0; 
bool processPaused = false;
unsigned long pauseStartTime = 0; 
unsigned long tempOkTime = 0;
bool waitingForStableTemp = false;

ProcessState state = ProcessState:: Idle;

void Idle() {
    if (celsiusgradusnik>=maxgradusnik && allowNewCycle){
        time = millis();
        state = ProcessState::Stabilizing;
    }
}

void Stabilizing() {
    if ((millis() - time >= timestabilization*1200000)) { 
        ledstart = millis();
        digitalWrite(5, LOW);
        allowNewCycle = false;
        state = ProcessState::HeadsPhase;
    }
    else{
        drawIdle(time);
    }
}

void Heads() {
    if (millis() - ledstart <= (timeotbora * 60000)) { // время 95% отбора
        procentotbor = 150;
        unsigned long cycleTime = (millis() - ledstart) % 3000;
        digitalWrite(5, (cycleTime < procentotbor) ? LOW : HIGH);
        vivodpokazanigolov();
        glavtemp = celsiusgradusnik + deltat;
        procentotbor = 1500; //ранее костыль
    }
    else{
        state=ProcessState::BodyPhase;
    }
}

void Body() {
    if (millis() - ledstart >= 172800000) {
        digitalWrite(5, HIGH);
        state = ProcessState::Stopped;
    }
    else{
        vivodpokazanitela();
        unsigned long cycleTime = (millis() - ledstart) % 3000;
        digitalWrite(5, (cycleTime < procentotbor) ? LOW : HIGH);
        
        if (celsiusgradusnik > glavtemp) {
            pauseStartTime = millis();
            if (procentotbor > 150){
                procentotbor = procentotbor - 150;
            }
            else{
                procentotbor = 0;
            }
            waitingForStableTemp = false;
            if (procentotbor ==0){
                state = ProcessState::Stopped;
            }
            else{
                state = ProcessState::Paused;
            }
        }
    }
}

void Paused() {
     // Процесс на паузе - мигаем с фиксированной частотой
    long cycleTime = (millis() - pauseStartTime) % 1000;
    digitalWrite(5, (cycleTime < 0) ? LOW : HIGH);
    
    // Проверяем 20-минутный таймер паузы
    if (millis() - pauseStartTime >= 1200000) { // 20 минут
        state = ProcessState::Stopped;
        waitingForStableTemp = false;
    }
    
    // Проверяем восстановление температуры
    if (celsiusgradusnik <= glavtemp) {
        if (!waitingForStableTemp) {
            // Первый раз температура упала - запускаем 5-секундный таймер
            tempOkTime = millis();
            waitingForStableTemp = true;
        }
        else if (millis() - tempOkTime >= 5000) { // 5 секунд стабильной температуры
            // Температура стабильно низкая 5 секунд - снимаем паузу
            state = ProcessState::BodyPhase;
            waitingForStableTemp = false;
        }
    }
    else {
        // Температура снова поднялась - сбрасываем 5-секундный таймер
        waitingForStableTemp = false;
    }
}

void Stopped() {
    // Обработка остановки
}

void updateProcess(){
    switch(state){
        case ProcessState::Idle:
            Idle();
            break;
        case ProcessState::Stabilizing:
            Stabilizing();
            break;
        case ProcessState::HeadsPhase:
            Heads();
            break;
        case ProcessState::BodyPhase:
            Body();
            break;
        case ProcessState::Paused:
            Paused();
            break;
        case ProcessState::Stopped:
            Stopped(); //возможно тут обработка не нужна, ведь останока идет в main по procent otbor,а вот функция stop() нужна, в ней будут флаги, чтобы не заходить в функции основного цикла
            break;
    }
}
