#include "Input.h"
#include "State.h"
#include "Hardware.h"

void vvodogranichenia(char key) {
  if (key >= '0' && key <= '9') {
    vvod = vvod * 10 + (key - '0');
  }
  else if (key == '*') { // Сброс ввода
    vvod = 0;
  }
  else if (key == '#') {
    if (position == 0) {
      maxzmeitemp = vvod;
    }                   // Подтверждение числа
    if (position == 1) {
      maxgradusnik = vvod;
    }
    if(position ==2){
      maxcube = vvod;
    }
    if(position ==3){
      deltat = vvod/10.0;
    }
    if(position ==4){
      timeotbora = vvod;
    }
    if(position ==5){
      timestabilization = vvod;
    }
    vvod = 0;
  }
}
