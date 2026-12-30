#include "Process.h"
#include "Hardware.h"
#include "State.h"
#include "Display.h"

float glavtemp = 10000;
unsigned long ledstart = 0; 
bool otchet = false;
unsigned long time = 0; 
static bool processPaused = false;
static unsigned long pauseStartTime = 0; 
static unsigned long tempOkTime = 0;
static bool waitingForStableTemp = false;

enum class ProcessState {
    Idle,           // Ожидание запуска
    Stabilizing,    // Стабилизация
    HeadsPhase,     // Первая временная фаза
    BodyPhase,      // Вторая временная фаза
    Paused,         // Пауза
    Stopped         // Процесс остановлен
};

ProcessState state = ProcessState:: Idle;

void Idle() {
    time = millis();
    drawIdle(time);
    state = ProcessState::Stabilizing;
}

void Stabilizing() {
    if ((millis() - time >= timestabilization*1200000)) { 
        ledstart = millis();
        digitalWrite(5, LOW);
        allowNewCycle = false;
    }
    else{
        state = ProcessState::HeadsPhase;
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
    }
    else{
        vivodpokazanitela();
        unsigned long cycleTime = (millis() - ledstart) % 3000;
        digitalWrite(5, (cycleTime < procentotbor) ? LOW : HIGH);
        
        if (celsiusgradusnik > glavtemp && !processPaused) {
            pauseStartTime = millis();
            procentotbor = procentotbor - 150;//250
            state = ProcessState::Paused;
            waitingForStableTemp = false;
        }
    }
}

void Paused() {
     // Процесс на паузе - мигаем с фиксированной частотой
    long cycleTime = (millis() - pauseStartTime) % 1000;
    digitalWrite(5, (cycleTime < 0) ? LOW : HIGH);
    
    // Проверяем 20-минутный таймер паузы
    if (millis() - pauseStartTime >= 1200000) { // 20 минут
        flagotkl = true;
        processPaused = false;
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
            processPaused = false;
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

void miganie() {
  // Логика активации мигания
  if (!otchet && !durationactive && celsiusgradusnik>=maxgradusnik && allowNewCycle) { 
    otchet = true;
    time = millis();
    display.fillRect(0,47,91,30,ILI9341_BLACK);
    display.setCursor(0,47);
    display.setTextColor(ILI9341_GREEN);
    display.setTextSize(2);
    display.print("stab:");
    display.println((millis() - time)/1200000);
  }
  // Активация через 500мс
  if (otchet && (millis() - time >= timestabilization*1200000) && !durationactive) {  //таймер на 20 минут (1200000)
    otchet = false;
    durationactive = true;
    ledstart = millis();
    digitalWrite(5, LOW);
    allowNewCycle = false;

  }
  // Логика мигания
  if (durationactive) {
    if (millis() - ledstart >= 172800000) { // 2 дня
        durationactive = false;
        digitalWrite(5, HIGH);
    } 
    else {
        static bool processPaused = false;
        static unsigned long pauseStartTime = 0; //что такое static и зачем?
        static unsigned long tempOkTime = 0;
        static bool waitingForStableTemp = false;
        
        if (processPaused) {
            // Процесс на паузе - мигаем с фиксированной частотой
            long cycleTime = (millis() - pauseStartTime) % 1000;
            digitalWrite(5, (cycleTime < 0) ? LOW : HIGH);
            
            // Проверяем 20-минутный таймер паузы
            if (millis() - pauseStartTime >= 1200000) { // 20 минут
                flagotkl = true;
                processPaused = false;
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
                    processPaused = false;
                    waitingForStableTemp = false;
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
            vivodpokazanigolov();
            glavtemp = celsiusgradusnik + deltat;
            procentotbor = 1500;//2500
        }
        else {
            vivodpokazanitela();
            unsigned long cycleTime = (millis() - ledstart) % 3000;//5000
            digitalWrite(5, (cycleTime < procentotbor) ? LOW : HIGH);
            
            if (celsiusgradusnik > glavtemp && !processPaused) {
                // Активируем паузу процесса
                pauseStartTime = millis();
                procentotbor = procentotbor - 150;//250
                processPaused = true;
                waitingForStableTemp = false;
            }
        }
    }
}
}
