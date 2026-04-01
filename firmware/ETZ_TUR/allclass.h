#include <Arduino.h>

#include <EEPROM.h>

#include <Servo.h>

#include <FastLED.h>

#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <AS5600.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_MOSI 51
#define OLED_CLK 52
#define OLED_DC 24
#define OLED_CS 23
#define OLED_RESET 25
#define black 840
#define blackblack 780

class OLEDMenu {
public:
  OLEDMenu(int upPin, int downPin, int selectPin, int count, String modeNames[]) {
    upBtn = upPin;
    downBtn = downPin;
    selectBtn = selectPin;
    modeCount = count;

    modes = new String[modeCount];
    for (int i = 0; i < modeCount; i++) {
      modes[i] = modeNames[i];
    }

    selected = 0;
    lastTime = 0;

    display = new Adafruit_SSD1306(128, 64, OLED_MOSI, OLED_CLK, OLED_DC, OLED_RESET, OLED_CS);
  }

  void init();
  void update();
  int getSelected();
  int getSelectedByLED();
  void showText(String text);
  void showMenu();
  void setLastTime(uint64_t timer);
  void calibr_sens();
  void sensorsdisp();
  void drawcar();
  void marvel();
  void start();
  void pause();
  void acumnegodai();

private:
  Adafruit_SSD1306* display;
  int upBtn, downBtn, selectBtn;
  int selected = 0;
  int modeSelected = -1;
  uint64_t lastTime;
  String* modes;
  int modeCount;

  void showSelected();
};

class encoder {
public:
  encoder() {
    encnow = 0;
    encold = 0;
    count = 0;
  }
  void encinit();
  bool count_enc();
  int32_t getEnc();
  void setEnc(int angle);

private:
  AS5600 enc;
  volatile int encnow;
  volatile int encold;
  volatile int count;
};

///////POINT/////////
struct Point {
  float x, y;
};
/////////////////////////////////
struct TWOFLOAT {
  float y1;
  float y2;
};
/////////////UART//////////
union FloatConverter {
  float f;
  uint8_t b[4];
};
///////////////////////////
//////////////////////////////////
class Motor {
public:
  Motor() {
    name = "мотор";
    nowPos = { 0, 0 };
    FORWARD = 1;
  }
  Motor(const char* mName, int dir, int step, int dir2, int step2, int dir3, int step3, Point start, OLEDMenu* display, bool forward = 1, bool forward2 = 0) {
    name = mName;
    DIRPIN = dir;
    STEPPIN = step;
    DIRPIN2 = dir2;
    STEPPIN2 = step2;
    DIRPIN3 = dir3;
    STEPPIN3 = step3;
    nowPos = start;
    FORWARD = forward;
    FORWARD2 = forward2;
    disp = display;
  }
  void goToPoint(Point pos, int maxSpeedX = 150, int maxSpeedY = 200);
  void goToPointSlow(Point pos, int maxSpeed = 250);
  void setStart(Point set);
  void StepperInit();
  Point getPos();

private:
  //encoder enc;
  const char* name;
  Point targetPos = { 0, 0 };
  Point nowPos;
  int stepsGo = 0;
  int STEPPIN, STEPPIN2, STEPPIN3;
  int DIRPIN, DIRPIN2, DIRPIN3;
  int timestep = 2000;
  bool FORWARD = 0;
  bool FORWARD2 = 0;
  bool FORWARD3 = 0;
  int acceleration = 5;
  float len = 137.5;
  int stepsperone = 3200;
  volatile int encodercount = 0;

  OLEDMenu* disp;
};

class Sensors {
public:
  Sensors() {
    pinLeft = 0;
    pinRight = 0;
  }
  Sensors(int sensor1, int sensor2) {
    pinLeft = sensor1;
    pinRight = sensor2;
  }
  void initSensors();
  void yCalibr(Motor& c);
  void calibr(Motor& c);
  bool ishereblack();
  void newpos();
  TWOFLOAT give_data_number();
  void data_four_num();
  void writeUart(float value);
  float outVoltage();

private:
  int pinLeft, pinRight;
  int pinEnd = 46;
  int LedPin = 33;
  int isblackLeft = EEPROM.read(0) * 4;
  int isblackRight = EEPROM.read(1) * 4;
};

class Paint {
public:
  Paint(int servoPin, int dir, int step, Point startPos, int needPlus, OLEDMenu* display) {
    SERVO = servoPin;
    DIR = dir;
    STEP = step;
    start = startPos;
    need = needPlus;
    motors = Motor("motors", 39, 41, 67, 69, 35, 37, startPos, display);
  }
  void initServo();
  void initYStepper();
  void initDrive();
  void initSens();
  void downBrush();
  void upBrush();
  void drawLine(Point start, Point finish, int speed = 200);
  void drawDot(Point pos, int speed = 200);
  void drawLines(Point pos1, int lenLine, int lenBetweenLines, int countLines, int speed = 200);
  void drawDots(Point pos, int lenBetweenDots, int countDots, int speed = 200);
  void goingStartPos(int speed = 200);
  void backzone(int speed = 200);
  void calibr();
  void testsens();
  void drawMorze(int letter, Point start_pos, float lenLine, float lendot, float lenBetween, float speed = 200);
  void goingFirst(int speed = 200);
  void goingSecond(int speed = 200);
  void goToPoint(Point point, int speed = 200);
  void yCalibration();
  void drawCircle(Point centre, int radius, int speed = 200);
  void drawCircleAng(Point centre, int radius, double startAngle, double angleDegrees, int speed = 200);
  void drawMnogo(Point centre, int sides, int lengh, int speed = 200);
  void drawTriangle(Point p1, Point p2, Point p3, int speed = 200);
  void drawRectangle(Point start, int weight, int height, float angleDeg, int speed = 200);
  void drawStar(Point centre, int radius, int points, int speed = 200);
  void writeText(String string, int lenght, int height, Point posUP, int speed = 200, bool mirrorX = false, bool mirrorY = false);
  void foundDot();
  void drawSpiral(float centerX, float centerY, float gustota, int turns);
  void drawElips(Point centre, int a, int b, int speed);
  void drawHurt(Point start, int koef, int speed = 200);
  void sinus(int leny, int lenx, Point centre, float period);
  void drawLisa(Point start, int koef, int speed = 200);
  void drawLineAngle(Point start, float angleDeg, int length, int speed = 200);
  void shtrixLine(Point start, int len, int lenBtw, int count, float angleDeg, int speed = 200);
  void shtrixRect(Point start, int width, int height, int step, int speed = 200);
  void parabola(Point centre, int leny, int lenx, float a, float b, float c, int speed = 200);
  void shtrixRectTwoCorns(Point topLeft, Point bottomRight, int step, int speed = 200);
  void cosinus(int leny, int lenx, Point centre, float period);
  void foundDotCircle();
  void foundOtrez();
  Point getPositionOfrobot();
private:
  int STEP, DIR;
  int SERVO;
  Servo brush;
  int downPos = 0;
  int upPos = 50;
  Point start = { 0, 0 };
  Point now_position = { 0, 0 };
  int need = 0;
  Motor motors;
  Sensors sens;
};