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
String codes[TASKS_COUNT] = { "1", "2", "3", "4", "5", "six", "circle", "draw circle not all", "star + bred", "word", "find rect", "obvodka", "ostatok", "sudoku", "uartik", "TESTROBOT", "seventeen", "calibr", "down", "up" };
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
    // delay(1200);
    // digitalWrite(33, 1);

    // robot.goingStartPos(120);
    // // robot.drawDot({ 13, 0 }, 120);
    // // robot.drawLine({ 35, 0 }, { 63, 0 }, 120);
    // // robot.backzone(120);
    // digitalWrite(33, 0);
    robot.goingStartPos(120);
    robot.drawRectangle({ 130, 130 }, 120, 120, 90, 100);
    robot.drawDot({ 70, 70 });
    robot.drawCircle({ 70, 70 }, 60, 120);
    robot.drawMnogo({ 70, 70 }, 3, 105);
    robot.backzone(120);
  }
  void second() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.goingStartPos(120);
    robot.foundDotCircle();
    robot.backzone(120);
  }
  void third() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.goingStartPos(120);
    robot.foundOtrez();
    robot.backzone(120);
  }
  void fourth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.goingStartPos(120);
    robot.drawLine({ 10, 10 }, { 10, 110 });
    robot.backzone(120);
  }
  void fifth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.goingStartPos(120);
    bool mas[4][4] = {
      { 0, 0, 0 },
      { 0, 0, 0 },
      { 0, 0, 0 },
      { 0, 0, 0 }
    };
    robot.goToPoint({ 35 + 30, 28 }, 80);
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        if (analogRead(A0) > blackblack) {
          mas[j][i] = 1;
          robot.downBrush();
          robot.upBrush();
        }
        robot.goToPoint({ 35 + 28 + 23 * (j + 1), 28 + 20 * i }, 80);
      }
      robot.goToPoint({ 35 + 28, 28 + 20 * (i + 1) }, 80);
    }

    robot.goToPoint({ 35, 28 }, 80);
    bool stop = 0;
    int goingUp = 0, goingRight = 0;
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        if (mas[j + 1][i] == 0) {
          robot.drawLine(robot.getPositionOfrobot(), { robot.getPositionOfrobot().x + 23, robot.getPositionOfrobot().y }, 100);
          goingUp++;
          j++;
        } else if (mas[j][i + 1] == 0) {
          robot.drawLine(robot.getPositionOfrobot(), { robot.getPositionOfrobot().x, robot.getPositionOfrobot().y + 20 }, 100);
          goingRight++;
          i++;
        } else {
          robot.goToPoint({ robot.getPositionOfrobot().x + 23, robot.getPositionOfrobot().y }, 100);
        }
        // if (goingRight == 3 && goingUp == 3) {
        //   stop = 1;
        //   break;
        // }
      }
      // if (goingRight == 3 && goingUp == 3)
      //   break;
      robot.goToPoint({ 35, robot.getPositionOfrobot().y + 20 }, 100);
    }
    robot.backzone();
  }
  void sixth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    //robot.goingStartPos(5000);
    robot.goingStartPos(120);

    //robot.drawCircle({100, 100}, 10, 120);
    //robot.drawMnogo({95, 100}, 6, 4);
    robot.drawLine({ 0, 0 }, { 100, 100 });
  }
  void seventh() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.goingStartPos(200);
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
    // robot.goingStartPos(200);
    // robot.drawRectangle({ 60, 60 }, 80, 5, 210);*
    // robot.drawTriangle({ 70, 0 }, { 80, 100 }, { 0, 110 });
    robot.drawStar({ 50, 50 }, 20, 5, 120);
  }
  void tenth() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.goingStartPos(120);
    robot.writeText("NAVI", 20, 20, { 20, 20 }, 100, true, true);
    //robot.writeText("S II", 20, 20, {0, 30});
  }
  void eleven() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.goingStartPos(120);
    robot.foundDot();
  }
  void twelve() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    int ne = 25;
    int data = 330;
    int n = 0, n2 = 0, n3 = 0, n4 = 0, n5 = 0, n6 = 0;
    int a = 0, b = 0;
    robot.goingStartPos(120);
    int pos = 50 + ne;
    for (int i = 0; i < 3; i++) {
      robot.goToPoint({ pos, 25 }, 120);
      delay(100);
      if (analogRead(A0) > data)
        a = 1;
      else
        Serial.println(analogRead(A0));
      delay(1000);
      pos += 10;
      robot.goToPoint({ pos, 25 }, 120);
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
      robot.goToPoint({ pos - 5, pos2 }, 120);
      delay(100);
      if (analogRead(A0) > data)
        a = 1;
      else
        Serial.println(analogRead(A0));
      delay(1000);
      robot.goToPoint({ pos + 5, pos2 }, 120);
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
    robot.goingStartPos(120);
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
    robot.goingStartPos(200);
    //robot.drawLine({20, 20}, {50, 50}, 200);
    //robot.drawLineAngle({20, 20}, 50, 70, 150);
    //robot.shtrixLine({50, 50}, 10, 5, 3, 20, 120);
    //robot.drawRectangle({100, 100}, 50, 20, 100, 100);
    robot.parabola({ 50, 50 }, 100, 100, 0.5, 5, 3, 120);
    robot.shtrixRect({ 20, 20 }, 50, 70, 2, 120);
    robot.cosinus(50, 50, { 200, 50 }, 4);

    robot.backzone();
  }
  void sixteen() {  ////////////////////////////////////////////////////////////////////////ТЕСТОВОЕ ЗАДАНИЕ
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    digitalWrite(33, 1);
    robot.goingStartPos(200);
    menu.showText(String(analogRead(A0)));
    // robot.drawLine({ 150, 5 }, { 0, 5 }, 120);
    // robot.drawLine({ 0, 5 }, { 0, 155 }, 120);
    // robot.backzone(200);
    digitalWrite(33, 0);
  }
  void seventeen() {
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    // robot.goingStartPos(200);
    // robot.drawSpiral(100, 60, 1, 3);
    // robot.backzone(200);
    ///////////////УЧИТЫВАТЬ ТОЛЩИНУ ПЕРА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!///////////////////
    robot.goingStartPos(200);
    //robot.drawElips({50, 70}, 10, 20, 200);
    //robot.drawHurt({80, 90}, 1);
    robot.sinus(50, 100, { 0, 80 }, 3);
    robot.backzone(200);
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
  static bool fl = 1;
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

  if (sens.outVoltage() > 14.4) {
    menu.update();
    int temp = menu.getSelected();
    tasks.doing(temp);
  } else {
    if (fl) {
      menu.acumnegodai();
      fl = 0;
    }
  }
  smart_delay();
  Serial.println(analogRead(A0));
  Serial.println(digitalRead(46));
}

void smart_delay() {
  static uint64_t timer = millis();
  while (millis() - timer < 10)
    ;
  timer = millis();
}
