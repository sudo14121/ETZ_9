#include "allclass.h"

//////////////////////////FOR POINT +-normalized
Point operator-(Point a, Point b) {
  return { a.x - b.x, a.y - b.y };
}
Point operator+(Point a, Point b) {
  return { a.x + b.x, a.y + b.y };
}
Point normalized(Point p) {
  float len = sqrt(p.x * p.x + p.y * p.y);
  return { p.x / len, p.y / len };
}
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
  int dist1 = sqrt(pow(now_position.x - start.x, 2) + pow(now_position.y - start.y, 2));
  int dist2 = sqrt(pow(now_position.x - finish.x, 2) + pow(now_position.y - finish.y, 2));
  if (dist2 < dist1) {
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

  motors.goToPoint({ centre.x + radius * cos(startRad), centre.y + radius * sin(startRad) }, speed);
  downBrush();

  if (angleRad >= 0) {
    for (double a = startRad; a <= startRad + angleRad; a += 0.02) {
      motors.goToPoint({ centre.x + radius * cos(a), centre.y + radius * sin(a) }, speed);
    }
  } else {
    for (double a = startRad; a >= startRad + angleRad; a -= 0.02) {
      motors.goToPoint({ centre.x + radius * cos(a), centre.y + radius * sin(a) }, speed);
    }
  }
  delay(500);
  upBrush();
}
void Paint::drawMnogo(Point centre, int sides, int lengh, int speed) {
  float radius = lengh / 2 / sin(M_PI / sides);

  double ang = 2 * M_PI / sides;

  motors.goToPointSlow({ centre.x + radius * cos(0), centre.y + radius * sin(0) }, speed);
  downBrush();

  for (int i = 1; i <= sides; i++) {
    double angle = i * ang;
    motors.goToPointSlow({ centre.x + radius * cos(angle), centre.y + radius * sin(angle) }, speed);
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
  motors.goToPointSlow({ start.x + weight, start.y }, speed);
  motors.goToPointSlow({ start.x + weight, start.y - height }, speed);
  motors.goToPointSlow({ start.x, start.y - height }, speed);
  motors.goToPointSlow({ start.x, start.y }, speed);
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
    Serial.println(analogRead(A0));
    motors.goToPoint({ motors.getPos().x + plus, 0 }, speed);
    sens.newpos();
  }
  /*while (sens.ishereblack()) {
    motors.goToPoint({ motors.getPos().x + plus, 0 }, speed);
    sens.newpos();
  }*/
  delay(1000);
  motors.setStart({ -need - 11, 0 });
  motors.goToPoint({ -need, 0 }, 2000);

  yCalibration();
  while (!sens.ishereblack()) {
    motors.goToPoint({ -need, motors.getPos().y + plus }, speed);
    sens.newpos();
  }
  motors.setStart({ motors.getPos().x, -8 });

  motors.goToPoint({ 0, 0 });
}
void Paint::writeText(String string, int lenght, int height, Point posUP, int speed = 3000, bool mirrorX = false, bool mirrorY = false) {
  Point startPos = posUP;
  int x = startPos.x, y = startPos.y;

  auto transform = [&](Point p) -> Point {
    if (mirrorX)
      p.x = x + height - (p.x - x);

    if (mirrorY)
      p.y = y + lenght - (p.y - y);

    return p;
  };
  auto goToM = [&](Point p, int spd) {
    motors.goToPoint(transform(p), spd);
  };

  auto lineM = [&](Point p1, Point p2, int spd) {
    drawLine(transform(p1), transform(p2), spd);
  };

  auto circleM = [&](Point c, int r, int spd) {
    drawCircle(transform(c), r, spd);
  };

  auto circleAngM = [&](Point c, int r, int start, int sweep, int spd) {
    if (mirrorX)
      start = 180 - start;

    if (mirrorY)
      start = 360 - start;

    while (start < 0) start += 360;
    while (start >= 360) start -= 360;

    drawCircleAng(transform(c), r, start, sweep, spd);
  };

  for (int i = 0; i < string.length(); i++) {
    x = startPos.x + i * (height + 10);
    y = startPos.y;

    switch (string[i]) {
      case 'A':  //А
        goToM({ x, y + lenght }, speed);
        downBrush();
        goToM({ x + (int)(0.5 * height), y }, speed);
        goToM({ x + height, y + lenght }, speed);
        upBrush();
        lineM({ x + (height / 4), y + lenght / 2 }, { x + height * 3 / 4, y + lenght / 2 }, speed);
        break;

      case 'B':  //Б
        goToM({ x, y + lenght }, speed);
        downBrush();
        goToM({ x, y }, speed);
        goToM({ x + height, y }, speed);
        upBrush();
        circleAngM({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        lineM({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        lineM({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);
        break;

      case 'V':  //В
        lineM({ x, y + lenght }, { x, y }, speed);
        circleAngM({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        lineM({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        lineM({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);

        circleAngM({ x + height * 3 / 4, y + lenght - height * 3 / 4 }, height / 4, 270, 180, speed);
        lineM({ x + height * 3 / 4, y }, { x, y }, speed);
        break;
      case 'G':  //Г
        goToM({ x, y + lenght }, speed);
        downBrush();
        goToM({ x, y }, speed);
        goToM({ x + height, y }, speed);
        upBrush();
        break;
      case 'D':  //Д
        goToM({ x, y + lenght }, speed);
        downBrush();
        goToM({ x + (int)(0.5 * height), y }, speed);
        goToM({ x + height, y + lenght }, speed);
        upBrush();
        lineM({ x, y + lenght }, { x + height, y + lenght }, speed);

        goToM({ x + height, y + lenght }, speed);
        downBrush();
        goToM({ x + height + height / 4, y + lenght }, speed);
        goToM({ x + height + height / 4, y + lenght + lenght / 3 }, speed);
        upBrush();

        goToM({ x, y + lenght }, speed);
        downBrush();
        goToM({ x - height / 4, y + lenght }, speed);
        goToM({ x - height / 4, y + lenght + lenght / 3 }, speed);
        upBrush();
        break;
      case 'E':  //E
        goToM({ x, y + lenght }, speed);
        downBrush();
        goToM({ x, y }, speed);
        goToM({ x + height, y }, speed);
        upBrush();
        lineM({ x, y + lenght / 2 }, { x + height, y + lenght / 2 }, speed);
        lineM({ x, y + lenght }, { x + height, y + lenght }, speed);
        break;
      case 'J':  //Ж
        lineM({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        lineM({ x, y }, { x + height / 2, y + lenght / 2 }, speed);
        lineM({ x + height / 2, y + lenght / 2 }, { x, y + lenght }, speed);
        lineM({ x + height, y }, { x + height / 2, y + lenght / 2 }, speed);
        lineM({ x + height / 2, y + lenght / 2 }, { x + height, y + lenght }, speed);
        break;
      case 'Z':  //З
        circleAngM({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        lineM({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        lineM({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);

        circleAngM({ x + height * 3 / 4, y + lenght - height * 3 / 4 }, height / 4, 270, 180, speed);
        lineM({ x + height * 3 / 4, y }, { x, y }, speed);
        break;
      case 'I':  // И
        goToM({ x, y }, speed);
        downBrush();
        goToM({ x, y + lenght }, speed);
        goToM({ x + height, y }, speed);
        goToM({ x + height, y + lenght }, speed);
        upBrush();
        break;
      case 'K':  // К
        lineM({ x, y }, { x, y + lenght }, speed);
        lineM({ x, y + height / 2 }, { x + height, y + lenght }, speed);
        lineM({ x, y + height / 2 }, { x + height, y }, speed);
        break;
      case 'L':  // Л
        goToM({ x, y + lenght }, speed);
        downBrush();
        goToM({ x + (int)(0.5 * height), y }, speed);
        goToM({ x + height, y + lenght }, speed);
        upBrush();
        break;
      case 'M':  // М
        goToM({ x, y + lenght }, speed);
        downBrush();
        goToM({ x, y }, speed);
        goToM({ x + height / 2, y + lenght / 2 }, speed);
        goToM({ x + height, y }, speed);
        goToM({ x + height, y + lenght }, speed);
        upBrush();
        break;
      case 'N':  // Н
        lineM({ x, y }, { x, y + lenght }, speed);
        lineM({ x, y + lenght / 2 }, { x + height, y + lenght / 2 }, speed);
        lineM({ x + height, y }, { x + height, y + lenght }, speed);
        break;
      case 'O':  // О
        circleM({ x + height / 2, y + height / 2 }, height / 2, speed);
        break;
      case 'P':  // П
        lineM({ x, y }, { x, y + lenght }, speed);
        lineM({ x, y }, { x + height, y }, speed);
        lineM({ x + height, y }, { x + height, y + lenght }, speed);
        break;
      case 'R':  // Р
        lineM({ x, y }, { x, y + lenght }, speed);
        circleAngM({ x + height * 3 / 4, y + lenght - height * 3 / 4 }, height / 4, 270, 180, speed);
        lineM({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        lineM({ x + height * 3 / 4, y }, { x, y }, speed);
        break;
      case 'S':  // С
        circleAngM({ x + height / 2, y + lenght / 2 }, height / 2, 45, 270, speed);
        break;
      case 'T':  // Т
        lineM({ x, y }, { x + height, y }, speed);
        lineM({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        break;
      case 'U':  // У
        lineM({ x + height, y }, { x, y + lenght }, speed);
        lineM({ x + height / 2, y + lenght / 2 }, { x, y }, speed);
        break;
      case 'F':  // Ф
        lineM({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        circleAngM({ x + height * 3 / 4, y + lenght - height * 3 / 4 }, height / 4, 270, 180, speed);
        lineM({ x + height * 1 / 4, y }, { x + height * 3 / 4, y }, speed);
        lineM({ x + height * 1 / 4, y + lenght / 2 }, { x + height * 3 / 4, y + lenght / 2 }, speed);
        circleAngM({ x + height * 1 / 4, y + lenght - height * 3 / 4 }, height / 4, 90, 180, speed);
        break;
      case 'X':  // Х
        lineM({ x, y }, { x + height, y + lenght }, speed);
        lineM({ x + height, y }, { x, y + lenght }, speed);
        break;
      case 'C':  // Ц
        goToM({ x, y }, speed);
        downBrush();
        goToM({ x, y + lenght }, speed);
        goToM({ x + height, y + lenght }, speed);
        goToM({ x + height, y }, speed);
        upBrush();
        goToM({ x + height, y + lenght }, speed);
        downBrush();
        goToM({ x + height + height / 4, y + lenght }, speed);
        goToM({ x + height + height / 4, y + lenght + lenght / 3 }, speed);
        upBrush();
        break;
      case 'H':  //Ч
        lineM({ x + height, y }, { x + height, y + lenght }, speed);
        circleAngM({ x + height / 2, y }, height / 2, 90, 90, speed);
        lineM({ x + height, y + lenght / 2 }, { x + height, y + lenght / 2 }, speed);
        break;
      case 'W':  // Ш
        goToM({ x, y }, speed);
        downBrush();
        goToM({ x, y + lenght }, speed);
        goToM({ x + height, y + lenght }, speed);
        goToM({ x + height, y }, speed);
        upBrush();
        lineM({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        break;
      case 'Q':  // Щ
        goToM({ x, y }, speed);
        downBrush();
        goToM({ x, y + lenght }, speed);
        goToM({ x + height, y + lenght }, speed);
        goToM({ x + height, y }, speed);
        upBrush();
        lineM({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        goToM({ x + height, y + lenght }, speed);
        downBrush();
        goToM({ x + height + height / 4, y + lenght }, speed);
        goToM({ x + height + height / 4, y + lenght + lenght / 3 }, speed);
        upBrush();
        break;
      case '+':  // Ъ
        lineM({ x, y + lenght }, { x, y }, speed);
        circleAngM({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        lineM({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        lineM({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);
        lineM({ x, y }, { x - height / 4, y }, speed);
        break;
      case '`':  //Ы
        lineM({ x, y + lenght }, { x, y }, speed);
        circleAngM({ x + height * 3 / 4 - 2, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        lineM({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        lineM({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);
        lineM({ x + height, y }, { x + height, y + lenght }, speed);
        break;
      case '*':  //Ь
        lineM({ x, y + lenght }, { x, y }, speed);
        circleAngM({ x + height * 3 / 4, y + lenght - height / 4 }, height / 4, 270, 180, speed);
        lineM({ x + height * 3 / 4, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        lineM({ x + height * 3 / 4, y + lenght }, { x, y + lenght }, speed);
        break;
      case '=':  //Э
        circleAngM({ x + height / 2, y + lenght / 2 }, height / 2, 270 - 45, 270, speed);
        lineM({ x + height, y + lenght / 2 }, { x, y + lenght / 2 }, speed);
        break;
      case '/':  //Ю
        lineM({ x, y }, { x, y + lenght }, speed);
        lineM({ x, y + lenght / 2 }, { x + height / 4, y + lenght / 2 }, speed);
        circleM({ x + height * 3 / 4, y + lenght / 2 }, height / 2, speed);
        break;
      case 'Y':  //Я
        lineM({ x + height, y }, { x + height, y + lenght }, speed);
        lineM({ x + height, y + lenght / 2 }, { x + height / 4, y + lenght / 2 }, speed);
        circleAngM({ x + height / 4, y + lenght - height * 3 / 4 }, height / 4, 90, 180, speed);
        lineM({ x + height, y }, { x + height / 4, y }, speed);
        lineM({ x + height, y + lenght / 2 }, { x, y + lenght }, speed);
        break;
      case '1':
        lineM({ x + height / 2, y }, { x + height / 2, y + lenght }, speed);
        break;
      case '2':
        goToM({ x, y }, speed);
        downBrush();
        goToM({ x + height, y }, speed);
        goToM({ x + height, y + lenght / 2 }, speed);
        goToM({ x, y + lenght / 2 }, speed);
        goToM({ x, y + lenght }, speed);
        goToM({ x + height, y + lenght }, speed);
        upBrush();
        break;
      case '3':
        goToM({ x, y }, speed);
        downBrush();
        goToM({ x + height, y }, speed);
        goToM({ x + height, y + lenght / 2 }, speed);
        goToM({ x, y + lenght / 2 }, speed);
        goToM({ x + height, y + lenght / 2 }, speed);
        goToM({ x + height, y + lenght }, speed);
        goToM({ x, y + lenght }, speed);
        upBrush();
        break;
      case '4':
        goToM({ x, y }, speed);
        downBrush();
        goToM({ x, y + lenght / 2 }, speed);
        goToM({ x + height, y + lenght / 2 }, speed);
        goToM({ x + height, y }, speed);
        goToM({ x + height, y + lenght }, speed);
        upBrush();
        break;
      case '5':
        goToM({ x + height, y }, speed);
        downBrush();
        goToM({ x, y }, speed);
        goToM({ x, y + lenght / 2 }, speed);
        goToM({ x + height, y + lenght / 2 }, speed);
        goToM({ x + height, y + lenght }, speed);
        goToM({ x, y + lenght }, speed);
        upBrush();
        break;
      case '6':
        goToM({ x + height, y }, speed);
        downBrush();
        goToM({ x, y }, speed);
        goToM({ x, y + lenght / 2 }, speed);
        goToM({ x + height, y + lenght / 2 }, speed);
        goToM({ x + height, y + lenght }, speed);
        goToM({ x, y + lenght }, speed);
        goToM({ x, y + lenght / 2 }, speed);
        upBrush();
        break;
      case '7':
        goToM({ x, y }, speed);
        downBrush();
        goToM({ x + height, y }, speed);
        goToM({ x + height, y + lenght }, speed);
        upBrush();
        break;
      case '8':
        goToM({ x, y }, speed);
        downBrush();
        goToM({ x + height, y }, speed);
        goToM({ x + height, y + lenght / 2 }, speed);
        goToM({ x, y + lenght / 2 }, speed);
        goToM({ x, y }, speed);
        goToM({ x, y + lenght }, speed);
        goToM({ x + height, y + lenght }, speed);
        goToM({ x + height, y + lenght / 2 }, speed);
        upBrush();
        break;
      case '9':
        goToM({ x, y }, speed);
        downBrush();
        goToM({ x + height, y }, speed);
        goToM({ x + height, y + lenght / 2 }, speed);
        goToM({ x, y + lenght / 2 }, speed);
        goToM({ x, y }, speed);
        upBrush();
        lineM({ x + height, y + lenght / 2 }, { x + height, y + lenght }, speed);
        lineM({ x + height, y + lenght }, { x, y + lenght }, speed);
        break;
      case '0':
        goToM({ x, y }, speed);
        downBrush();
        goToM({ x + height, y }, speed);
        goToM({ x + height, y + lenght }, speed);
        goToM({ x, y + lenght }, speed);
        goToM({ x, y }, speed);
        upBrush();
        break;
      case ' ':
        break;
      case '-':
        lineM({ x, y + lenght / 2 }, { x + height, y + lenght / 2 }, speed);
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
  motors.goToPoint({ -40, 0 }, speed);
}
void Paint::calibr() {
  sens.calibr(motors);
  Serial.println(EEPROM.read(0) * 4);
  Serial.println(EEPROM.read(1) * 4);
  motors.goToPoint({ 20, 0 }, 2500);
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
void Paint::foundDot() {
  motors.goToPoint({ 70, 20 }, 2000);
  Point pos1 = { 0, 0 }, pos2 = { 0, 0 };

  while (analogRead(A0) < black) {
    while (analogRead(A0) < black && motors.getPos().y < 127) {
      motors.goToPoint({ motors.getPos().x, motors.getPos().y + 1 }, 5000);
      Serial.println(motors.getPos().y);
    }
    if (analogRead(A0) > black)
      break;
    else
      motors.goToPoint({ motors.getPos().x + 2.5, 20 }, 5000);
  }
  drawDot({ motors.getPos().x - 35, motors.getPos().y }, 1500);
  pos1 = { motors.getPos().x - 35, motors.getPos().y };
  motors.goToPoint({ 170, 127 }, 2000);
  while (analogRead(A0) < black) {
    while (analogRead(A0) < black && motors.getPos().y > 20) {
      motors.goToPoint({ motors.getPos().x, motors.getPos().y - 1 }, 5000);
      Serial.println(motors.getPos().y);
    }
    if (analogRead(A0) > black)
      break;
    else
      motors.goToPoint({ motors.getPos().x - 2.5, 127 }, 5000);
  }
  drawDot({ motors.getPos().x - 30, motors.getPos().y }, 1500);
  pos2 = { motors.getPos().x - 30, motors.getPos().y };
  float cx = (pos1.x + pos2.x) / 2, cy = (pos1.y + pos2.y) / 2;
  float angle = atan2(pos2.y - pos1.y, pos2.x - pos1.x) - atan2(70.0, 50.0);
  Point pos3 = { cx + 70.0 / 2 * cos(angle) - 90.0 / 2 * sin(angle) + 30, cy + 70.0 / 2 * sin(angle) + 90.0 / 2 * cos(angle) };
  Point pos4 = { cx - 70.0 / 2 * cos(angle) - 90.0 / 2 * sin(angle) + 30, cy - 70.0 / 2 * sin(angle) + 90.0 / 2 * cos(angle) };
  Point pos5 = { cx - 70.0 / 2 * cos(angle) + 90.0 / 2 * sin(angle) + 30, cy - 70.0 / 2 * sin(angle) - 90.0 / 2 * cos(angle) };
  Point pos6 = { cx + 70.0 / 2 * cos(angle) + 90.0 / 2 * sin(angle) + 30, cy + 70.0 / 2 * sin(angle) - 90.0 / 2 * cos(angle) };

  float len = sqrt(pow(pos3.x - pos4.x, 2) + pow(pos3.y - pos4.y, 2));
  float len2 = sqrt(pow(pos4.x - pos5.x, 2) + pow(pos4.y - pos5.y, 2));
  float len3 = sqrt(pow(pos5.x - pos6.x, 2) + pow(pos5.y - pos6.y, 2));
  float len4 = sqrt(pow(pos6.x - pos3.x, 2) + pow(pos6.y - pos3.y, 2));
  drawLine({ pos3.x - (pos3.x - pos4.x) * 10 / len, pos3.y - (pos3.y - pos4.y) * 10 / len }, { pos4.x + (pos3.x - pos4.x) * 10 / len, pos4.y + (pos3.y - pos4.y) * 10 / len }, 2000);
  drawLine({ pos4.x - (pos4.x - pos5.x) * 10 / len2, pos4.y - (pos4.y - pos5.y) * 10 / len2 }, { pos5.x + (pos4.x - pos5.x) * 10 / len2, pos5.y + (pos4.y - pos5.y) * 10 / len2 }, 2000);
  drawLine({ pos5.x - (pos5.x - pos6.x) * 10 / len3, pos5.y - (pos5.y - pos6.y) * 10 / len3 }, { pos6.x + (pos5.x - pos6.x) * 10 / len3, pos6.y + (pos5.y - pos6.y) * 10 / len3 }, 2000);
  drawLine({ pos6.x - (pos6.x - pos3.x) * 10 / len4, pos6.y - (pos6.y - pos3.y) * 10 / len4 }, { pos3.x + (pos6.x - pos3.x) * 10 / len4, pos3.y + (pos6.y - pos3.y) * 10 / len4 }, 2000);

  float r = 10;

  // pos3
  drawCircleAng(pos2, 10, atan2(pos4.y - pos3.y, pos4.x - pos3.x) * 180 / PI + 180, 90, 2500);

  // pos4

  drawCircleAng(
    { pos4.x - ((10 / sin(acos(normalized(pos3 - pos4).x * normalized(pos5 - pos4).x + normalized(pos3 - pos4).y * normalized(pos5 - pos4).y) / 2.0)) * normalized(normalized(pos3 - pos4) + normalized(pos5 - pos4)).x),
      pos4.y - ((10 / sin(acos(normalized(pos3 - pos4).x * normalized(pos5 - pos4).x + normalized(pos3 - pos4).y * normalized(pos5 - pos4).y) / 2.0)) * normalized(normalized(pos3 - pos4) + normalized(pos5 - pos4)).y) },
    10, atan2(pos5.y - pos4.y, pos5.x - pos4.x) * 180 / PI + 180, 90, 2500);
  // pos5
  drawCircleAng(pos1, 10, atan2(pos6.y - pos5.y, pos6.x - pos5.x) * 180 / PI + 180, 90, 2500);

  // pos6
  drawCircleAng(
    { pos6.x - ((10 / sin(acos(normalized(pos3 - pos6).x * normalized(pos5 - pos6).x + normalized(pos3 - pos6).y * normalized(pos5 - pos6).y) / 2.0)) * normalized(normalized(pos3 - pos6) + normalized(pos5 - pos6)).x),
      pos6.y - ((10 / sin(acos(normalized(pos3 - pos6).x * normalized(pos5 - pos6).x + normalized(pos3 - pos6).y * normalized(pos5 - pos6).y) / 2.0)) * normalized(normalized(pos3 - pos6) + normalized(pos5 - pos6)).y) },
    10, atan2(pos5.y - pos4.y, pos5.x - pos4.x) * 180 / PI + 180, 90, 2500);
  //drawCircle({ motors.getPos().x + need - 2, motors.getPos().y}, 10);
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