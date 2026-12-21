#include "Hardware.h"
#include <SPI.h>

#define TFT_CS   -1
#define TFT_DC   9
#define TFT_RST  8

Adafruit_ILI9341 display(TFT_CS, TFT_DC, TFT_RST);

const byte ROWS = 4; //число строк у нашей клавиатуры
const byte COLS = 4; //число столбцов у нашей клавиатуры
char hexaKeys[ROWS][COLS] = {// здесь мы располагаем названия наших клавиш, как на клавиатуре,для удобства пользования
  {'D', '#', '0', '*'},
  {'C', '9', '8', '7'},
  {'B', '6', '5', '4'},
  {'A', '3', '2', '1'}
};

byte colPins[ROWS] = {22,23,25,27}; //к каким выводам подключаем управление строками    35, 33, 31, 29
byte rowPins[COLS] = {29,31,33,35}; //к каким выводам подключаем управление столбцами   27, 25, 23, 22

//передаем все эти данные библиотеке:
Keypad customKeypad = Keypad( makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);
