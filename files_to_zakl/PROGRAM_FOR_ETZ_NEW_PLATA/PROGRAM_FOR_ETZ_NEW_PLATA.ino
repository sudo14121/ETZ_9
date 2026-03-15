//Данная программа способна выполнять разные задания с выбором режима
//КОД КОТОРЫЙ ВЫПОЛНЯЕТ ТЕСТОВОЕ ЗАДАНИЕ РАСОПЛОЖЕН СО СТРОКИ 309 по строку 317 в данном документе (PROGRAM_FOR_ETZ_NEW_PLATA.ino)
//Данный код также выполняет некоторые задания с регионального тура и задания, расположеные на сайте для тренировки
#include "allclass.h"

#define TASKS_COUNT 20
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
String codes[TASKS_COUNT] = { "1", "2", "3", "4", "five", "six", "circle", "draw circle not all", "star + bred", "word", "find rect", "obvodka", "ostatok", "sudoku", "uartik", "TESTROBOT", "seventeen", "calibr", "down", "up" };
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
    delay(1200);
    digitalWrite(33, 1);

    robot.goingStartPos(2000);
    // robot.drawDot({ 13, 0 }, 2000);
    // robot.drawLine({ 35, 0 }, { 63, 0 }, 2000);
    // robot.backzone(2000);
    digitalWrite(33, 0);
  }
  void second() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    digitalWrite(33, 1);

    check_x();
    menu.showText(String(x));
    digitalWrite(33, 0);

    robot.goingStartPos(2000);
    robot.drawMorze(x, { 75, 0 }, 8, 1.5, 6, 2000);

    robot.backzone(2000);
  }
  void third() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    delay(1200);
    digitalWrite(33, 1);

    robot.goingStartPos(2000);

    if (!one)
      robot.goingFirst(2000);
    else {
      robot.drawDot({ 220, 0 }, 2000);
    }
    robot.backzone(2000);
    digitalWrite(33, 0);
  }
  void fourth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    delay(1200);
    digitalWrite(33, 1);

    robot.goingStartPos(2000);

    robot.goingSecond(2000);

    robot.backzone(2000);
    digitalWrite(33, 0);
  }
  void fifth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.goingStartPos(2000);

    robot.goToPoint({ 100, 100 }, 2000);

    robot.goToPoint({ 0, 10 }, 2000);
  }
  void sixth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    //robot.goingStartPos(5000);
    robot.goingStartPos(2000);

    //robot.drawCircle({100, 100}, 10, 2000);
    //robot.drawMnogo({95, 100}, 6, 4);
    robot.drawLine({ 0, 0 }, { 100, 100 });
  }
  void seventh() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.goingStartPos(2000);
    robot.drawLine({ 40, 90 }, { 40, 90 + 40 });
    robot.drawDot({ 40, 50 + 40 });
    robot.drawCircle({ 40, 90 }, 40);
  }
  void eighth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.drawCircleAng({ 0, 70 }, 30, 0, 180);
    robot.drawMnogo({ 50, 75 }, 8, 10);
  }
  void nineth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    // robot.goingStartPos(2000);
    // robot.drawRectangle({ 60, 60 }, 80, 5, 2100);
    // robot.drawTriangle({ 70, 0 }, { 80, 100 }, { 0, 110 });
    robot.drawStar({ 50, 50 }, 20, 5, 2000);
  }
  void tenth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.goingStartPos(2000);
    robot.writeText("NAVI", 20, 20, { 20, 20 }, 1000, true, true);
    //robot.writeText("S II", 20, 20, {0, 30});
  }
  void eleven() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.goingStartPos(2000);
    robot.foundDot();
  }
  void twelve() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    int ne = 25;
    int data = 330;
    int n = 0, n2 = 0, n3 = 0, n4 = 0, n5 = 0, n6 = 0;
    int a = 0, b = 0;
    robot.goingStartPos(2000);
    int pos = 50 + ne;
    for (int i = 0; i < 3; i++) {
      robot.goToPoint({ pos, 25 }, 2000);
      delay(100);
      if (analogRead(A0) > data)
        a = 1;
      else
        Serial.println(analogRead(A0));
      delay(1000);
      pos += 10;
      robot.goToPoint({ pos, 25 }, 2000);
      delay(100);
      if (analogRead(A0) > data)
        b = 1;
      else
        Serial.println(analogRead(A0));
      delay(1000);
      pos += 20;
      int comb = (b << 1) | a;
      Serial.println(comb);
      if (i == 0) n = comb;
      else if (i == 1) n2 = comb;
      else n3 = comb;
      a = 0, b = 0;
    }
    int pos2 = 45;
    for (int i = 0; i < 3; i++) {
      robot.goToPoint({ pos - 5, pos2 }, 2000);
      delay(100);
      if (analogRead(A0) > data)
        a = 1;
      else
        Serial.println(analogRead(A0));
      delay(1000);
      robot.goToPoint({ pos + 5, pos2 }, 2000);
      delay(100);
      if (analogRead(A0) > data)
        b = 1;
      else
        Serial.println(analogRead(A0));
      delay(1000);
      pos2 += 30;
      int comb = (b << 1) | a;
      Serial.println(comb);
      if (i == 0) n4 = comb;
      else if (i == 1) n5 = comb;
      else n6 = comb;
      a = 0, b = 0;
    }
    japan(n, n2, n3, n4, n5, n6);
    robot.backzone(2500);
  }
  void thirteen() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.goingStartPos(2000);
  }
  void forteen() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    int count = 0;
    for (float i = -8; i <= 8; i += 0.2) {
      sens.writeUart(i);
      delay(30);
      TWOFLOAT twemp = sens.give_data_number();
      delay(30);
      if (twemp.y1 != -9.0) {
        Serial.print("x = ");
        menu.showText(String(twemp.y1));
        menu.showText(String(twemp.y2));
        Serial.println(i);
        Serial.println(twemp.y1);
        Serial.println(twemp.y2);
      }
    }
    Serial.println("ВСЕ ТАКТО");
  }
  void fifteen() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
  }
  void sixteen() { ////////////////////////////////////////////////////////////////////////ТЕСТОВОЕ ЗАДАНИЕ
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    digitalWrite(33, 1);
    robot.goingStartPos(3000);
    robot.drawLine({ 150, 5 }, { 0, 5 }, 2000);
    robot.drawLine({ 0, 5 }, { 0, 155 }, 2000);
    robot.backzone(3000);
    digitalWrite(33, 0);
  }
  void seventeen() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
  }
  void eightteen() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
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
  Serial.println(analogRead(A0));
}

void smart_delay() {
  static uint64_t timer = millis();
  while (millis() - timer < 10)
    ;
  timer = millis();
}
