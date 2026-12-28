#include "Input.h"
#include "State.h"
#include "Hardware.h"
#include "Display.h"

uint16_t vvod =0;

void vvodogranichenia(char key) {
  switch (key){
    case '0':case '1':case '2': case '3': case '4':case '5':case '6':case '7':case '8':case '9':
      if ((vvod * 10 + (key - '0'))<=UINT16_MAX){
        vvod = vvod * 10 + (key - '0'); break;
      }
      else{
        vvod =0;
      }
    case 'A':
      position --; break;
    case 'B':
      position++; break;
    case 'C':
      sospechka = !sospechka; break;
    case 'D':
      nastroiactive = !nastroiactive; break;
    case '*':
      vvod =0; break;
    case '#':
      swtch(position); nastroiky(position); break;

    default: break;
    }
}

void swtch(int position){
  switch (position) {
    case 0:
      maxzmeitemp = vvod; break;
    case 1:
      maxgradusnik = vvod; break;
    case 2:
      maxcube = vvod; break;
    case 3:
      deltat = vvod/10.0; break;
    case 4:
      timeotbora = vvod; break;
    case 5:
      timestabilization = vvod; break;

    default: break;
  }
    vvod = 0;
}
