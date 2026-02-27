#include "allclass.h"

//////////////////////////////////////////////////////////////////
void Paint::initServo() {
  brush.attach(SERVO);
  brush.write(upPos);
  delay(500);
}
void Paint::initYStepper() {
  pinMode(DIR, OUTPUT);
  pinMode(STEP, OUTPUT);
}
void Paint::initDrive() {
  motors.StepperInit();
}
void Paint::initSens() {
  sens = Sensors(56, 54);
}
void Paint::downBrush() {
  brush.write(downPos);
  delay(500);
}
void Paint::upBrush() {
  brush.write(upPos);
  delay(500);
}
void Paint::goToPoint(Point point, int speed) {
  now_position = motors.getPos();
  motors.goToPoint(point, speed);
}
void Paint::yCalibration() {
  sens.yCalibr(motors);
  Point p1 = { motors.getPos().x, 0 };
  motors.setStart(p1);
}
void Paint::drawLine(Point start, Point finish, int speed) {
  now_position = motors.getPos();
  if (start.x < now_position.x) {
    motors.goToPoint(finish, speed);
    downBrush();
    motors.goToPoint(start, speed);
    upBrush();
  } else {
    {
      motors.goToPoint(start, speed);
      downBrush();
      motors.goToPoint(finish, speed);
      upBrush();
    }
  }
}
void Paint::drawDot(Point pos, int speed) {
  motors.goToPoint(pos, speed);

  downBrush();
  upBrush();
}
void Paint::drawLines(Point pos, int lenLine, int lenBetweenLines, int countLines, int speed) {
  for (int i = 0; i < countLines; i++) {
    drawLine(pos, { pos.x + lenLine, 0 }, speed);
    pos = { motors.getPos().x + lenBetweenLines, 0 };
  }
}
void Paint::drawDots(Point pos, int lenBetweenDots, int countDots, int speed) {
  for (int i = 0; i < countDots; i++) {
    drawDot(pos, speed);
    pos = { motors.getPos().x + lenBetweenDots, 0 };
  }
}
void Paint::drawCircle(Point centre, int radius, int speed) {
  motors.goToPoint({ centre.x + radius, centre.y }, speed);
  downBrush();

  float prevX = centre.x + radius;
  float prevY = centre.y;

  for (float theta = 1; theta <= 360; theta += 1) {
    float newX = centre.x + radius * cos(theta * M_PI / 180.0);
    float newY = centre.y + radius * sin(theta * M_PI / 180.0);

    motors.goToPoint({ newX, newY }, speed);

    prevX = newX;
    prevY = newY;
  }

  upBrush();
}
void Paint::drawCircleAng(Point centre, int radius, double startAngle, double angleDegrees, int speed) {
  double startRad = startAngle * M_PI / 180.0;
  double angleRad = angleDegrees * M_PI / 180.0;
  double endRad = startRad + angleRad;

  int startX = centre.x + radius * cos(startRad);
  int startY = centre.y + radius * sin(startRad);

  motors.goToPoint({ startX, startY }, speed);
  downBrush();

  for (double angle = startRad; angle <= endRad; angle += 0.02) {
    motors.goToPoint({ centre.x + radius * cos(angle), centre.y + radius * sin(angle) }, speed);
  }

  upBrush();
}
void Paint::drawMnogo(Point centre, int sides, int lengh, int speed) {
  float radius = lengh / 2 / sin(M_PI / sides);

  double ang = 2 * M_PI / sides;

  motors.goToPoint({ centre.x + radius * cos(0), centre.y + radius * sin(0) }, speed);
  downBrush();

  for (int i = 1; i <= sides; i++) {
    double angle = i * ang;
    motors.goToPoint({ centre.x + radius * cos(angle), centre.y + radius * sin(angle) }, speed);
  }

  upBrush();
}
void Paint::drawTriangle(Point p1, Point p2, Point p3, int speed) {
  motors.goToPoint(p1, speed);
  downBrush();
  motors.goToPoint(p2, speed);
  motors.goToPoint(p3, speed);
  motors.goToPoint(p1, speed);
  upBrush();
}
void Paint::drawRectangle(Point start, int weight, int height, int speed) {
  motors.goToPoint(start, speed);
  downBrush();
  motors.goToPoint({ start.x + weight, start.y }, speed);
  motors.goToPoint({ start.x + weight, start.y - height }, speed);
  motors.goToPoint({ start.x, start.y - height }, speed);
  motors.goToPoint({ start.x, start.y }, speed);
  upBrush();
}
void Paint::drawStar(Point centre, int radius, int points, int speed) {
  double angleStep = 2 * M_PI / points;
  double startAngle = M_PI / 2;
  int x1 = centre.x + radius * cos(startAngle);
  int y1 = centre.y + radius * sin(startAngle);
  int x2 = centre.x + (radius / 2) * cos(startAngle);
  int y2 = centre.y + (radius / 2) * sin(startAngle);


  motors.goToPoint({ x2, y2 }, speed);
  downBrush();

  for (int i = 1; i <= points; i++) {
    double angle = startAngle + i * angleStep;
    x1 = centre.x + radius * cos(angle);
    y1 = centre.y + radius * sin(angle);
    angle += angleStep / 2;
    x2 = centre.x + (radius / 2) * cos(angle);
    y2 = centre.y + (radius / 2) * sin(angle);
    motors.goToPoint({ x1, y1 }, speed);
    motors.goToPoint({ x2, y2 }, speed);
  }
  upBrush();
}
void Paint::goingStartPos(int speed) {
  int plus = 1;
  while (!sens.ishereblack()) {
    motors.goToPoint({ motors.getPos().x + plus, 0 }, speed);
    sens.newpos();
  }
  /*while (sens.ishereblack()) {
    motors.goToPoint({ motors.getPos().x + plus, 0 }, speed);
    sens.newpos();
  }*/
  motors.setStart({ 0, 0 });
  motors.goToPoint({ 11, 0 }, 2000);
  motors.setStart({ -need, 0 });
}
void Paint::writeText(String string, int lenght, int height, Point posUP, int speed = 3000) {
  Point startPos = posUP;

  for (int i = 0; i < string.length(); i++) {
    int x = startPos.x + i * (height + 10);
    int y = startPos.y;

    switch (string[i]) {
      case 'A':  //А
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x + (int)(0.5 * height), y }, speed);
        motors.goToPoint({ x + height, y + lenght }, speed);
        upBrush();
        drawLine({ x + (height / 4), y + lenght / 2 }, { x + height * 3 / 4, y + lenght / 2 }, speed);
        break;

      case 'B':  //Б
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x, y }, speed);
        motors.goToPoint({ x + height, y }, speed);
        upBrush();
        drawCircleAng({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);
        break;

      case 'V':  //В
        drawLine({ x, y + lenght }, { x, y }, speed);
        drawCircleAng({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);

        drawCircleAng({ x + height * 3 / 4, y + lenght - height * 3 / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y }, { x, y }, speed);
        break;
      case 'G':  //Г
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x, y }, speed);
        motors.goToPoint({ x + height, y }, speed);
        upBrush();
        break;
      case 'D':  //Д
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x + (int)(0.5 * height), y }, speed);
        motors.goToPoint({ x + height, y + lenght }, speed);
        upBrush();
        drawLine({ x, y + lenght }, { x + height, y + lenght });

        motors.goToPoint({ x + height, y + lenght });
        downBrush();
        motors.goToPoint({ x + height + height / 4, y + lenght });
        motors.goToPoint({ x + height + height / 4, y + lenght + lenght / 3 });
        upBrush();

        motors.goToPoint({ x, y + lenght });
        downBrush();
        motors.goToPoint({ x - height / 4, y + lenght });
        motors.goToPoint({ x - height / 4, y + lenght + lenght / 3 });
        upBrush();
        break;
      case 'E':  //E
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x, y }, speed);
        motors.goToPoint({ x + height, y }, speed);
        upBrush();
        drawLine({ x, y + lenght / 2 }, { x + height, y + lenght / 2 }, speed);
        drawLine({ x, y + lenght }, { x + height, y + lenght }, speed);
        break;
      case 'J':  //Ж
        drawLine({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        drawLine({ x, y }, { x + height / 2, y + lenght / 2 }, speed);
        drawLine({ x + height / 2, y + lenght / 2 }, { x, y + lenght }, speed);
        drawLine({ x + height, y }, { x + height / 2, y + lenght / 2 }, speed);
        drawLine({ x + height / 2, y + lenght / 2 }, { x + height, y + lenght }, speed);
        break;
      case 'Z':  //З
        drawCircleAng({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);

        drawCircleAng({ x + height * 3 / 4, y + lenght - height * 3 / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y }, { x, y }, speed);
        break;
      case 'I':  // И
        motors.goToPoint({ x, y }, speed);
        downBrush();
        motors.goToPoint({ x, y + lenght }, speed);
        motors.goToPoint({ x + height, y }, speed);
        motors.goToPoint({ x + height, y + lenght }, speed);
        upBrush();
        break;
      case 'K':  // К
        drawLine({ x, y }, { x, y + lenght }, speed);
        drawLine({ x, y + height / 2 }, { x + height, y + lenght }, speed);
        drawLine({ x, y + height / 2 }, { x + height, y }, speed);
        break;
      case 'L':  // Л
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x + (int)(0.5 * height), y }, speed);
        motors.goToPoint({ x + height, y + lenght }, speed);
        upBrush();
        break;
      case 'M':  // М
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x, y }, speed);
        motors.goToPoint({ x + height / 2, y + lenght / 2 }, speed);
        motors.goToPoint({ x + height, y }, speed);
        motors.goToPoint({ x + height, y + lenght }, speed);
        upBrush();
        break;
      case 'N':  // Н
        drawLine({ x, y }, { x, y + lenght }, speed);
        drawLine({ x, y + lenght / 2 }, { x + height, y + lenght / 2 }, speed);
        drawLine({ x + height, y }, { x + height, y + lenght }, speed);
        break;
      case 'O':  // О
        drawCircle({ x + height / 2, y + height / 2 }, height / 2, speed);
        break;
      case 'P':  // П
        drawLine({ x, y }, { x, y + lenght }, speed);
        drawLine({ x, y }, { x + height, y }, speed);
        drawLine({ x + height, y }, { x + height, y + lenght }, speed);
        break;
      case 'R':  // Р
        drawLine({ x, y }, { x, y + lenght }, speed);
        drawCircleAng({ x + height * 3 / 4, y + lenght - height * 3 / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y }, { x, y }, speed);
        break;
      case 'S':  // С
        drawCircleAng({ x + height / 2, y + lenght / 2 }, height / 2, 45, 270, speed);
        break;
      case 'T':  // Т
        drawLine({ x, y }, { x + height, y }, speed);
        drawLine({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        break;
      case 'U':  // У
        drawLine({ x + height, y }, { x, y + lenght }, speed);
        drawLine({ x + height / 2, y + lenght / 2 }, { x, y }, speed);
        break;
      case 'F':  // Ф
        drawLine({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        drawCircleAng({ x + height * 3 / 4, y + lenght - height * 3 / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 1 / 4, y }, { x + height * 3 / 4, y }, speed);
        drawLine({ x + height * 1 / 4, y + lenght / 2 }, { x + height * 3 / 4, y + lenght / 2 }, speed);
        drawCircleAng({ x + height * 1 / 4, y + lenght - height * 3 / 4 }, height / 4, 90, 180, speed);
        break;
      case 'X':  // Х
        drawLine({ x, y }, { x + height, y + lenght }, speed);
        drawLine({ x + height, y }, { x, y + lenght }, speed);
        break;
      case 'C':  // Ц
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x + height, y });
        upBrush();
        motors.goToPoint({ x + height, y + lenght });
        downBrush();
        motors.goToPoint({ x + height + height / 4, y + lenght });
        motors.goToPoint({ x + height + height / 4, y + lenght + lenght / 3 });
        upBrush();
        break;
      case 'H':  //Ч
        drawLine({ x + height, y }, { x + height, y + lenght }, speed);
        drawCircleAng({ x + height / 2, y }, height / 2, 90, 90, speed);
        drawLine({ x + height, y + lenght / 2 }, { x + height, y + lenght / 2 }, speed);
        break;
      case 'W':  // Ш
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x + height, y });
        upBrush();
        drawLine({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        break;
      case 'Q':  // Щ
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x + height, y });
        upBrush();
        drawLine({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        motors.goToPoint({ x + height, y + lenght });
        downBrush();
        motors.goToPoint({ x + height + height / 4, y + lenght });
        motors.goToPoint({ x + height + height / 4, y + lenght + lenght / 3 });
        upBrush();
        break;
      case '+':  // Ъ
        drawLine({ x, y + lenght }, { x, y }, speed);
        drawCircleAng({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);
        drawLine({ x, y }, { x - height / 4, y });
        break;
      case '`':  //Ы
        drawLine({ x, y + lenght }, { x, y }, speed);
        drawCircleAng({ x + height * 3 / 4 - 2, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);
        drawLine({ x + height, y }, { x + height, y + lenght }, speed);
        break;
      case '*':  //Ь
        drawLine({ x, y + lenght }, { x, y }, speed);
        drawCircleAng({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);
        break;
      case '=':  //Э
        drawCircleAng({ x + height / 2, y + lenght / 2 }, height / 2, 270 - 45, 270, speed);
        drawLine({ x + height, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        break;
      case '/':  //Ю
        drawLine({ x, y }, { x, y + lenght }, speed);
        drawLine({ x, y + lenght / 2 }, { x + height / 4, y + lenght / 2 }, speed);
        drawCircle({ x + height * 3 / 4, y + lenght / 2 }, height / 2, speed);
        break;
      case 'Y':  //Я
        drawLine({ x + height, y }, { x + height, y + lenght }, speed);
        drawLine({ x + height, y + lenght / 2 }, { x + height / 4, y + lenght / 2 }, speed);
        drawCircleAng({ x + height / 4, y + lenght - height * 3 / 4 }, height / 4, 90, 180, speed);
        drawLine({ x + height, y }, { x + height / 4, y }, speed);
        drawLine({ x + height, y + lenght / 2 }, { x, y + lenght }, speed);
        break;
      case '1':
        drawLine({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        break;
      case '2':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x + height, y + lenght });
        upBrush();
        break;
      case '3':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x, y + lenght });
        upBrush();
        break;
      case '4':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght });
        upBrush();
        break;
      case '5':
        motors.goToPoint({ x + height, y });
        downBrush();
        motors.goToPoint({ x, y });
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x, y + lenght });
        upBrush();
        break;
      case '6':
        motors.goToPoint({ x + height, y });
        downBrush();
        motors.goToPoint({ x, y });
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x, y + lenght / 2 });
        upBrush();
        break;
      case '7':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght });
        upBrush();
        break;
      case '8':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x, y });
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x + height, y + lenght / 2 });
        upBrush();
        break;
      case '9':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x, y });
        upBrush();
        drawLine({ x + height, y + lenght / 2 }, { x + height, y + lenght }, speed);
        drawLine({ x + height, y + lenght }, { x, y + lenght }, speed);
        break;
      case '0':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x, y });
        upBrush();
        break;
      case ' ':
        break;
      case '-':
        drawLine({x, y + lenght / 2}, {x + height, y + lenght / 2});
    }
  }
}
void Paint::writeTextMirror(String string, int lenght, int height, Point posUP, int speed = 3000) {
  Point startPos = posUP;

  for (int i = 0; i < string.length(); i++) {
    int x = startPos.x + i * (height + 10);
    int y = startPos.y;

    switch (string[i]) {
      case 'A':  //А
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x + (int)(0.5 * height), y }, speed);
        motors.goToPoint({ x + height, y + lenght }, speed);
        upBrush();
        drawLine({ x + (height / 4), y + lenght / 2 }, { x + height * 3 / 4, y + lenght / 2 }, speed);
        break;

      case 'B':  //Б
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x, y }, speed);
        motors.goToPoint({ x + height, y }, speed);
        upBrush();
        drawCircleAng({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);
        break;

      case 'V':  //В
        drawLine({ x, y + lenght }, { x, y }, speed);
        drawCircleAng({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);

        drawCircleAng({ x + height * 3 / 4, y + lenght - height * 3 / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y }, { x, y }, speed);
        break;
      case 'G':  //Г
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x, y }, speed);
        motors.goToPoint({ x + height, y }, speed);
        upBrush();
        break;
      case 'D':  //Д
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x + (int)(0.5 * height), y }, speed);
        motors.goToPoint({ x + height, y + lenght }, speed);
        upBrush();
        drawLine({ x, y + lenght }, { x + height, y + lenght });

        motors.goToPoint({ x + height, y + lenght });
        downBrush();
        motors.goToPoint({ x + height + height / 4, y + lenght });
        motors.goToPoint({ x + height + height / 4, y + lenght + lenght / 3 });
        upBrush();

        motors.goToPoint({ x, y + lenght });
        downBrush();
        motors.goToPoint({ x - height / 4, y + lenght });
        motors.goToPoint({ x - height / 4, y + lenght + lenght / 3 });
        upBrush();
        break;
      case 'E':  //E
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x, y }, speed);
        motors.goToPoint({ x + height, y }, speed);
        upBrush();
        drawLine({ x, y + lenght / 2 }, { x + height, y + lenght / 2 }, speed);
        drawLine({ x, y + lenght }, { x + height, y + lenght }, speed);
        break;
      case 'J':  //Ж
        drawLine({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        drawLine({ x, y }, { x + height / 2, y + lenght / 2 }, speed);
        drawLine({ x + height / 2, y + lenght / 2 }, { x, y + lenght }, speed);
        drawLine({ x + height, y }, { x + height / 2, y + lenght / 2 }, speed);
        drawLine({ x + height / 2, y + lenght / 2 }, { x + height, y + lenght }, speed);
        break;
      case 'Z':  //З
        drawCircleAng({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);

        drawCircleAng({ x + height * 3 / 4, y + lenght - height * 3 / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y }, { x, y }, speed);
        break;
      case 'I':  // И
        motors.goToPoint({ x, y }, speed);
        downBrush();
        motors.goToPoint({ x, y + lenght }, speed);
        motors.goToPoint({ x + height, y }, speed);
        motors.goToPoint({ x + height, y + lenght }, speed);
        upBrush();
        break;
      case 'K':  // К
        drawLine({ x, y }, { x, y + lenght }, speed);
        drawLine({ x, y + height / 2 }, { x + height, y + lenght }, speed);
        drawLine({ x, y + height / 2 }, { x + height, y }, speed);
        break;
      case 'L':  // Л
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x + (int)(0.5 * height), y }, speed);
        motors.goToPoint({ x + height, y + lenght }, speed);
        upBrush();
        break;
      case 'M':  // М
        motors.goToPoint({ x, y + lenght }, speed);
        downBrush();
        motors.goToPoint({ x, y }, speed);
        motors.goToPoint({ x + height / 2, y + lenght / 2 }, speed);
        motors.goToPoint({ x + height, y }, speed);
        motors.goToPoint({ x + height, y + lenght }, speed);
        upBrush();
        break;
      case 'N':  // Н
        drawLine({ x, y }, { x, y + lenght }, speed);
        drawLine({ x, y + lenght / 2 }, { x + height, y + lenght / 2 }, speed);
        drawLine({ x + height, y }, { x + height, y + lenght }, speed);
        break;
      case 'O':  // О
        drawCircle({ x + height / 2, y + height / 2 }, height / 2, speed);
        break;
      case 'P':  // П
        drawLine({ x, y }, { x, y + lenght }, speed);
        drawLine({ x, y }, { x + height, y }, speed);
        drawLine({ x + height, y }, { x + height, y + lenght }, speed);
        break;
      case 'R':  // Р
        drawLine({ x, y }, { x, y + lenght }, speed);
        drawCircleAng({ x + height * 3 / 4, y + lenght - height * 3 / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y }, { x, y }, speed);
        break;
      case 'S':  // С
        drawCircleAng({ x + height / 2, y + lenght / 2 }, height / 2, 45, 270, speed);
        break;
      case 'T':  // Т
        drawLine({ x, y }, { x + height, y }, speed);
        drawLine({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        break;
      case 'U':  // У
        drawLine({ x + height, y }, { x, y + lenght }, speed);
        drawLine({ x + height / 2, y + lenght / 2 }, { x, y }, speed);
        break;
      case 'F':  // Ф
        drawLine({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        drawCircleAng({ x + height * 3 / 4, y + lenght - height * 3 / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 1 / 4, y }, { x + height * 3 / 4, y }, speed);
        drawLine({ x + height * 1 / 4, y + lenght / 2 }, { x + height * 3 / 4, y + lenght / 2 }, speed);
        drawCircleAng({ x + height * 1 / 4, y + lenght - height * 3 / 4 }, height / 4, 90, 180, speed);
        break;
      case 'X':  // Х
        drawLine({ x, y }, { x + height, y + lenght }, speed);
        drawLine({ x + height, y }, { x, y + lenght }, speed);
        break;
      case 'C':  // Ц
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x + height, y });
        upBrush();
        motors.goToPoint({ x + height, y + lenght });
        downBrush();
        motors.goToPoint({ x + height + height / 4, y + lenght });
        motors.goToPoint({ x + height + height / 4, y + lenght + lenght / 3 });
        upBrush();
        break;
      case 'H':  //Ч
        drawLine({ x + height, y }, { x + height, y + lenght }, speed);
        drawCircleAng({ x + height / 2, y }, height / 2, 90, 90, speed);
        drawLine({ x + height, y + lenght / 2 }, { x + height, y + lenght / 2 }, speed);
        break;
      case 'W':  // Ш
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x + height, y });
        upBrush();
        drawLine({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        break;
      case 'Q':  // Щ
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x + height, y });
        upBrush();
        drawLine({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        motors.goToPoint({ x + height, y + lenght });
        downBrush();
        motors.goToPoint({ x + height + height / 4, y + lenght });
        motors.goToPoint({ x + height + height / 4, y + lenght + lenght / 3 });
        upBrush();
        break;
      case '+':  // Ъ
        drawLine({ x, y + lenght }, { x, y }, speed);
        drawCircleAng({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);
        drawLine({ x, y }, { x - height / 4, y });
        break;
      case '`':  //Ы
        drawLine({ x, y + lenght }, { x, y }, speed);
        drawCircleAng({ x + height * 3 / 4 - 2, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);
        drawLine({ x + height, y }, { x + height, y + lenght }, speed);
        break;
      case '*':  //Ь
        drawLine({ x, y + lenght }, { x, y }, speed);
        drawCircleAng({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        drawLine({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        drawLine({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);
        break;
      case '=':  //Э
        drawCircleAng({ x + height / 2, y + lenght / 2 }, height / 2, 270 - 45, 270, speed);
        drawLine({ x + height, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        break;
      case '/':  //Ю
        drawLine({ x, y }, { x, y + lenght }, speed);
        drawLine({ x, y + lenght / 2 }, { x + height / 4, y + lenght / 2 }, speed);
        drawCircle({ x + height * 3 / 4, y + lenght / 2 }, height / 2, speed);
        break;
      case 'Y':  //Я
        drawLine({ x + height, y }, { x + height, y + lenght }, speed);
        drawLine({ x + height, y + lenght / 2 }, { x + height / 4, y + lenght / 2 }, speed);
        drawCircleAng({ x + height / 4, y + lenght - height * 3 / 4 }, height / 4, 90, 180, speed);
        drawLine({ x + height, y }, { x + height / 4, y }, speed);
        drawLine({ x + height, y + lenght / 2 }, { x, y + lenght }, speed);
        break;
      case '1':
        drawLine({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        break;
      case '2':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x + height, y + lenght });
        upBrush();
        break;
      case '3':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x, y + lenght });
        upBrush();
        break;
      case '4':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght });
        upBrush();
        break;
      case '5':
        motors.goToPoint({ x + height, y });
        downBrush();
        motors.goToPoint({ x, y });
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x, y + lenght });
        upBrush();
        break;
      case '6':
        motors.goToPoint({ x + height, y });
        downBrush();
        motors.goToPoint({ x, y });
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x, y + lenght / 2 });
        upBrush();
        break;
      case '7':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght });
        upBrush();
        break;
      case '8':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x, y });
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x + height, y + lenght / 2 });
        upBrush();
        break;
      case '9':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght / 2 });
        motors.goToPoint({ x, y + lenght / 2 });
        motors.goToPoint({ x, y });
        upBrush();
        drawLine({ x + height, y + lenght / 2 }, { x + height, y + lenght }, speed);
        drawLine({ x + height, y + lenght }, { x, y + lenght }, speed);
        break;
      case '0':
        motors.goToPoint({ x, y });
        downBrush();
        motors.goToPoint({ x + height, y });
        motors.goToPoint({ x + height, y + lenght });
        motors.goToPoint({ x, y + lenght });
        motors.goToPoint({ x, y });
        upBrush();
        break;
      case ' ':
        break;
      case '-':
        drawLine({x, y + lenght / 2}, {x + height, y + lenght / 2});
    }
  }
}
void Paint::goingFirst(int speed) {
  motors.goToPoint({ 50, 0 }, 5000);
  int plus = 1;
  while (!sens.ishereblack()) {
    motors.goToPoint({ motors.getPos().x + plus, 0 }, speed);
    sens.newpos();
  }
  while (sens.ishereblack()) {
    motors.goToPoint({ motors.getPos().x + plus, 0 }, speed);
    sens.newpos();
  }
  while (sens.ishereblack()) {
    motors.goToPoint({ motors.getPos().x + plus, 0 }, speed);
    sens.newpos();
  }
  while (sens.ishereblack()) {
    motors.goToPoint({ motors.getPos().x + plus, 0 }, speed);
    sens.newpos();
  }

  int steppps = 0;
  int start = motors.getPos().x;

  motors.goToPoint({ (start + 5) + need + 1, 0 }, 5000);
  downBrush();
  upBrush();

  motors.goToPoint({ 80, 0 }, 5000);
}
void Paint::goingSecond(int speed) {
  motors.goToPoint({ 50, 0 }, 5000);
  int plus = 1;


  while (!sens.ishereblack()) {
    motors.goToPoint({ motors.getPos().x + plus, 0 }, speed);
    sens.newpos();
  }

  int nach = 0;

  while (sens.ishereblack()) {
    motors.goToPoint({ motors.getPos().x + plus, 0 }, speed);
    sens.newpos();
    nach++;
  }
  while (sens.ishereblack()) {
    motors.goToPoint({ motors.getPos().x + plus, 0 }, speed);
    sens.newpos();
    nach++;
  }
  while (sens.ishereblack()) {
    motors.goToPoint({ motors.getPos().x + plus, 0 }, speed);
    sens.newpos();
    nach++;
  }

  if (nach > 15) {
    motors.goToPoint({ motors.getPos().x + 5 + need, 0 }, speed);
    downBrush();
    upBrush();

    motors.goToPoint({ motors.getPos().x - 32.5, 0 }, speed);
    downBrush();
    upBrush();

  } else {

    while (!sens.ishereblack()) {
      motors.goToPoint({ motors.getPos().x + plus, 0 }, speed);
      sens.newpos();
    }

    motors.goToPoint({ motors.getPos().x + 34.5 + need, 0 }, speed);
    downBrush();
    upBrush();

    motors.goToPoint({ motors.getPos().x + 34, 0 }, speed);
    downBrush();
    upBrush();
  }
  motors.goToPoint({ 80, 0 }, 5000);
}
void Paint::backzone(int speed) {
  while (!sens.ishereblack()) {
    motors.goToPoint({ motors.getPos().x - 1, 0 }, speed);
    sens.newpos();
  }
  motors.goToPoint({ -need - 52, 0 }, speed);
}
void Paint::calibr() {
  sens.calibr(motors);
  Serial.println(EEPROM.read(0) * 4);
  Serial.println(EEPROM.read(1) * 4);
  motors.goToPoint({ 0, 0 }, 5000);
}
void Paint::testsens() {
  sens.newpos();
}
void Paint::drawMorze(int letter, Point start_pos, float lenLine, float lendot, float lenBetween, float speed) {
  const char* code = "";

  switch (letter) {

    case 10: code = "-----"; break;
    case 1: code = ".----"; break;
    case 2: code = "..---"; break;
    case 3: code = "...--"; break;
    case 4: code = "....-"; break;
    case 5: code = "....."; break;
    case 6: code = "-...."; break;
    case 7: code = "--..."; break;
    case 8: code = "---.."; break;
    case 9:
      code = "----.";
      break;
      /*
    case 'A': code = ".-"; break;
    case 'B': code = "-..."; break;
    case 'C': code = "-.-."; break;
    case 'D': code = "-.."; break;
    case 'E': code = "."; break;
    case 'F': code = "..-."; break;
    case 'G': code = "--."; break;
    case 'H': code = "...."; break;
    case 'I': code = ".."; break;
    case 'J': code = ".---"; break;
    case 'K': code = "-.-"; break;
    case 'L': code = ".-.."; break;
    case 'M': code = "--"; break;
    case 'N': code = "-."; break;
    case 'O': code = "---"; break;
    case 'P': code = ".--."; break;
    case 'Q': code = "--.-"; break;
    case 'R': code = ".-."; break;
    case 'S': code = "..."; break;
    case 'T': code = "-"; break;
    case 'U': code = "..-"; break;
    case 'V': code = "...-"; break;
    case 'W': code = ".--"; break;
    case 'X': code = "-..-"; break;
    case 'Y': code = "-.--"; break;
    case 'Z': code = "--.."; break;*/
  }

  Point position = start_pos;
  Point end_pos = position;

  for (int i = 0; code[i] != '\0'; i++) {
    char simbol = code[i];
    if (simbol == '.') {
      end_pos = { (int)(position.x + (lendot)), position.y };
      drawLine(position, end_pos, speed);
      position.x = end_pos.x + lenBetween;
    } else if (simbol == '-') {
      Point end_pos = { (int)(position.x + lenLine), position.y };
      drawLine(position, end_pos, speed);
      position.x = end_pos.x + lenBetween;
    }
  }
}
/*  case 'А': code = ".-"; break;
    case 'Б': code = "-..."; break;
    case 'В': code = ".--"; break;
    case 'Г': code = "--."; break;
    case 'Д': code = "-.."; break;
    case 'Е': code = "."; break;
    case 'Ё': code = "."; break;
    case 'Ж': code = "...-"; break;
    case 'З': code = "--.."; break;
    case 'И': code = ".."; break;
    case 'Й': code = ".---"; break;
    case 'К': code = "-.-"; break;
    case 'Л': code = ".-.."; break;
    case 'М': code = "--"; break;
    case 'Н': code = "-."; break;
    case 'О': code = "---"; break;
    case 'П': code = ".--."; break;
    case 'Р': code = ".-."; break;
    case 'С': code = "..."; break;
    case 'Т': code = "-"; break;
    case 'У': code = "..-"; break;
    case 'Ф': code = "..-."; break;
    case 'Х': code = "...."; break;
    case 'Ц': code = "-.-."; break;
    case 'Ч': code = "---."; break;
    case 'Ш': code = "----"; break;
    case 'Щ': code = "--.-"; break;
    case 'Ъ': code = "--.--"; break;
    case 'Ы': code = "-.--"; break;
    case 'Ь': code = "-..-"; break;
    case 'Э': code = "..-.."; break;
    case 'Ю': code = "..--"; break;
    case 'Я': code = ".-.-"; break;*/