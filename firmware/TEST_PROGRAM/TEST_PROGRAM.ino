#include "allclass.h"

#define TASKS_COUNT 1
#define STEPSFORONE 3200

#define DIGIT 18
#define ANALOG A4

#define DOPD 42
#define DOPD2 44
#define DOPD3 46
#define DOPA A1
#define DOPA2 A3
#define DOPA3 A5

int x = 0, y = 0;
bool one = 0;

//#define CALIBR
CRGB leds[3];
String codes[TASKS_COUNT] = { "TESTROBOT" };
OLEDMenu menu(29, 27, 26, TASKS_COUNT, codes);
OLEDMenu& ptr = menu;
OLEDMenu* ukazatel = &ptr;
Paint robot(28, 35, 37, { 0, 0 }, -35, ukazatel);
Sensors sens;

///////////////ввод морзе кнопочкой///////////
int lDot = 10000, lLine = 3 * lDot, lTime = lDot;
#define N 10
int times[N * 2 - 1] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
String input_OPA[N * 2 - 1] = { "", "", "", "", "", "", "", "", "" };

void check_x() {
  static bool last_state = 0;
  uint64_t timer = millis();
  bool current_state = digitalRead(18);
  while (millis() - timer < 2000) {
    current_state = digitalRead(18);
    if (current_state == 1 && last_state == 0) {
      delay(10);
      x++;
      timer = millis();
    }
    last_state = current_state;
  }
  x -= 1;
}

class TASKS {
public:
  TASKS() {
  }
  void doing(int mode) {
    if (mode != -1) {
      switch (mode) {
        case 0:
          first();
          break;
        case 1:
          second();
          break;
        case 2:
          third();
          break;
        case 3:
          fourth();
          break;
        case 4:
          fifth();
          break;
        case 5:
          sixth();
          break;
        case 6:
          seventh();
          break;
        case 7:
          eighth();
          break;
        case 8:
          nineth();
          break;
        case 9:
          tenth();
          break;
        case 10:
          eleven();
          break;
        case 11:
          twelve();
          break;
        case 12:
          thirteen();
          break;
        case 13:
          forteen();
          break;
        case 14:
          fifteen();
          break;
        case 15:
          sixteen();
          break;
        case 16:
          seventeen();
          break;
        case 17:
          calibr();
          break;
        case 18:
          down();
          break;
        case 19:
          up();
          break;
      }

      menu.showMenu();
      menu.setLastTime(millis());
    }
  }
  void first() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    //robot.goingStartPos(10000);
    robot.drawLine({ 150, 0 }, { 0, 0 }, 2200);
    robot.drawLine({ 0, 0 }, { 0, 150 }, 2200);
    robot.backzone(1000);
  }
  void second() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
  }
  void third() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
  }
  void fourth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
  }
  void fifth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
  }
  void sixth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
  }
  void seventh() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
  }
  void eighth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
  }
  void nineth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
  }
  void tenth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
  }
  void eleven() {
  }
  void twelve() {
  }
  void thirteen() {
  }
  void forteen() {
  }
  void fifteen() {
  }
  void sixteen() {
  }
  void seventeen() {
  }
  void eightteen() {
  }
  void calibr() {
    robot.calibr();
    menu.calibr_sens();
  }

  void down() {
    robot.downBrush();
  }

  void up() {
    robot.upBrush();
  }
private:
  uint64_t timer = millis();
};

TASKS tasks;

void setup() {
  Serial3.begin(9600, SERIAL_8N1);
  Serial.begin(115200);

  /*FastLED.addLeds<WS2812, DOPD3, GRB>(leds, 3);
  FastLED.clear();
  FastLED.setBrightness(150);*/

  robot.initDrive();
  robot.initSens();
  robot.initServo();
  menu.init();
  sens.initSensors();

  pinMode(ANALOG, INPUT);
  pinMode(DIGIT, INPUT_PULLUP);

  //pinMode(DOPD3, OUTPUT);

  /*input_morze();
  for (int j = 0; j < (2 * N - 1); j++) {
    Serial.print(input_OPA[j]);
  }*/
}

void loop() {

  // if (True) {
  //   if (menu.getSelectedByLED() == 0)
  //     FastLED.showColor(CRGB::Red);
  //   else if (menu.getSelectedByLED() == 1)
  //     FastLED.showColor(CRGB::Orange);
  //   else if (menu.getSelectedByLED() == 2)
  //     FastLED.showColor(CRGB::Green);
  //   else if (menu.getSelectedByLED() == 3)
  //     FastLED.showColor(CRGB::Yellow);
  //   else if (menu.getSelectedByLED() == 4)
  //     FastLED.showColor(CRGB::Purple);
  //   else if (menu.getSelectedByLED() == 5)
  //     FastLED.showColor(CRGB::Blue);
  //   else if (menu.getSelectedByLED() == 6)
  //     FastLED.showColor(CRGB::Pink);
  //   else if (menu.getSelectedByLED() == 7)
  //     FastLED.showColor(CRGB::DeepPink);
  //   else if (menu.getSelectedByLED() == 8)
  //     FastLED.showColor(CRGB::Brown);
  //   else if (menu.getSelectedByLED() == 9)
  //     FastLED.showColor(CRGB::Gray);
  //   FastLED.show();
  // }

  if (!digitalRead(18) && !one) one = 1;

  menu.update();
  int temp = menu.getSelected();
  tasks.doing(temp);

  smart_delay();
  //Serial.println(one);
  //Serial.println(analogRead(ANALOG));
}

void smart_delay() {
  static uint64_t timer = millis();
  while (millis() - timer < 10)
    ;
  timer = millis();
}
