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
  Point p1 = { motors.getPos().x, -20 };
  motors.setStart(p1);
  motors.goToPoint({ 0, 0 });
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

Point getEndPoint(Point start, float angleDeg, int length) {
  float angleRad = angleDeg * 3.14159 / 180.0;
  Point end;
  end.x = start.x + length * cos(angleRad);
  end.y = start.y + length * sin(angleRad);
  return end;
}
void Paint::drawLineAngle(Point start, float angleDeg, int length, int speed) {
  Point finish = getEndPoint(start, angleDeg, length);

  Point now_position = motors.getPos();
  int dist1 = sqrt(pow(now_position.x - start.x, 2) + pow(now_position.y - start.y, 2));
  int dist2 = sqrt(pow(now_position.x - finish.x, 2) + pow(now_position.y - finish.y, 2));

  if (dist2 < dist1) {
    motors.goToPoint(finish, speed);
    downBrush();
    motors.goToPoint(start, speed);
    upBrush();
  } else {
    motors.goToPoint(start, speed);
    downBrush();
    motors.goToPoint(finish, speed);
    upBrush();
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
  for (float theta = 1; theta <= 360; theta += 1) {
    float newX = centre.x + radius * cos(theta * M_PI / 180.0);
    float newY = centre.y + radius * sin(theta * M_PI / 180.0);

    motors.goToPoint({ newX, newY }, speed);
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
void Paint::drawRectangle(Point start, int weight, int height, float angleDeg, int speed) {
  float rad = angleDeg * M_PI / 180.0;
  float c = cos(rad);
  float s = sin(rad);

  Point p1 = start;
  Point p2 = { start.x + weight * c, start.y + weight * s };
  Point p3 = { p2.x - height * s, p2.y + height * c };
  Point p4 = { start.x - height * s, start.y + height * c };

  motors.goToPoint(p1, speed);
  downBrush();
  motors.goToPointSlow(p2, speed);
  motors.goToPointSlow(p3, speed);
  motors.goToPointSlow(p4, speed);
  motors.goToPointSlow(p1, speed);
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
  float lineLenght = 28.5 + 4;
  motors.setStart({ -need - lineLenght, 0 });
  motors.goToPoint({ -need, 0 }, 2000);

  yCalibration();
  /*
  while (!sens.ishereblack()) {
    motors.goToPoint({ -need, motors.getPos().y + plus }, speed);
    sens.newpos();
  }*/
  //motors.setStart({ motors.getPos().x, 0 });

  motors.goToPoint({ 0, 0 });
}
void Paint::writeText(String string, int lenght, int height, Point posUP, int speed = 200, bool mirrorX = false, bool mirrorY = false) {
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
Point Paint::getPositionOfrobot()
{
  return motors.getPos();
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
  motors.goToPoint({ -30, 0 }, speed);
}
void Paint::calibr() {
  sens.calibr(motors);
  Serial.println(EEPROM.read(0) * 4);
  Serial.println(EEPROM.read(1) * 4);
  motors.goToPoint({ 20, 0 }, 200);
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
void Paint::foundDotCircle() {
  motors.goToPoint({ 230, 25 }, 120);
  Point pos1 = { 0, 0 }, pos2 = { 0, 0 };

  while (analogRead(A0) < black) {
    while (analogRead(A0) < black && motors.getPos().y < 140) {
      motors.goToPoint({ motors.getPos().x, motors.getPos().y + 1 }, 200);
      Serial.println(motors.getPos().y);
    }
    if (analogRead(A0) > black)
      break;
    else
      motors.goToPoint({ motors.getPos().x - 5, 25 }, 200);
  }
  pos1 = { motors.getPos().x + need, motors.getPos().y };
  drawDot(pos1, 120);

  // motors.goToPoint({pos1.x - 5, pos1.y - 25});

  // while (analogRead(A0) < black) {
  //   while (analogRead(A0) < black && motors.getPos().y < 140) {
  //     motors.goToPoint({ motors.getPos().x, motors.getPos().y + 1 }, 130);
  //     Serial.println(motors.getPos().y);
  //   }
  //   if (analogRead(A0) > black)
  //     break;
  //   else
  //     motors.goToPoint({ motors.getPos().x - 5, 25 }, 130);
  // }
  // pos2 = { motors.getPos().x + need, motors.getPos().y };
  // drawDot(pos2, 120);

  Point centreCircle = { pos1.x - 20, pos1.y };
  drawLine({ centreCircle.x + 40, centreCircle.y }, { centreCircle.x - 40, centreCircle.y });
  drawLine({ centreCircle.x, centreCircle.y + 40 }, { centreCircle.x, centreCircle.y - 40 });

  drawCircle(centreCircle, 35);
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
  pos1 = { motors.getPos().x - 35, motors.getPos().y };
  drawDot(pos1, 1500);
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
  pos2 = { motors.getPos().x - 30, motors.getPos().y };
  drawDot(pos2, 1500);

  float cx = (pos1.x + pos2.x) / 2;
  float cy = (pos1.y + pos2.y) / 2;
  float angle = atan2(pos2.y - pos1.y, pos2.x - pos1.x) - atan2(70.0, 50.0);
  Point ex = { cos(angle), sin(angle) };
  Point ey = { -sin(angle), cos(angle) };
  Point offset = { 0, 0 };
  Point pos3 = { cx + ex.x * 35 + ey.x * 45 + offset.x, cy + ex.y * 35 + ey.y * 45 + offset.y };
  Point pos4 = { cx - ex.x * 35 + ey.x * 45 + offset.x, cy - ex.y * 35 + ey.y * 45 + offset.y };
  Point pos5 = { cx - ex.x * 35 - ey.x * 45 + offset.x, cy - ex.y * 35 - ey.y * 45 + offset.y };
  Point pos6 = { cx + ex.x * 35 - ey.x * 45 + offset.x, cy + ex.y * 35 - ey.y * 45 + offset.y };

  drawLine(pos3, pos4);
  drawLine(pos4, pos5);
  drawLine(pos5, pos6);
  drawLine(pos6, pos3);
}
void Paint::drawSpiral(float centerX, float centerY, float gustota, int turns) {
  Point p;
  float maxTheta = 2 * PI * turns;
  p.x = centerX + gustota * 0 * cos(0);
  p.y = centerY + gustota * 0 * sin(0);

  motors.goToPoint(p);

  downBrush();
  for (float theta = 0.02; theta <= maxTheta; theta += 0.02) {
    float r = gustota * theta;

    p.x = centerX + r * cos(theta);
    p.y = centerY + r * sin(theta);

    motors.goToPoint(p);
  }
  upBrush();
}

void Paint::drawElips(Point centre, int a, int b, int speed) {
  //sqrt(x) / sqrt(a) + sqrt(y) / sqrt(b) = 1;
  motors.goToPoint({ centre.x + a, centre.y }, speed);
  downBrush();

  for (float theta = 1; theta <= 360; theta += 1) {
    float newX = centre.x + a * cos(theta * M_PI / 180.0);
    float newY = centre.y + b * sin(theta * M_PI / 180.0);

    motors.goToPoint({ newX, newY }, speed);
  }

  upBrush();
}

void Paint::foundOtrez() {
  Point first = {0, 0}, second = {0, 0};
  Point x = { 0, 0 };
  Point xStart = { 0, 0 };
  goToPoint({ 45, 40 });
  Point pos1 = { 0, 0 }, pos2 = { 0, 0 }, pos3 = { 0, 0 };
  while (analogRead(A0) < black && motors.getPos().x < 250) {
    motors.goToPoint({ motors.getPos().x + 1, motors.getPos().y }, 120);
    // Serial.println(motors.getPos().y);
  }
  if (analogRead(A0) > black) {
    xStart.x = motors.getPos().x;
    while (analogRead(A0) > blackblack) {
      motors.goToPoint({ motors.getPos().x + 1, motors.getPos().y }, 120);
    }
    x.x = motors.getPos().x;
    pos1 = { motors.getPos().x + need, motors.getPos().y };
    if (pos1.x < 100) first = pos1;
    else second = { pos1.x - (x.x - xStart.x), pos1.y };
  }
  goToPoint({ 45, 100 });
  while (analogRead(A0) < black && motors.getPos().x < 250) {
    motors.goToPoint({ motors.getPos().x + 1, motors.getPos().y }, 120);
    // Serial.println(motors.getPos().y);
  }
  if (analogRead(A0) > black) {
    xStart.x = motors.getPos().x;
    while (analogRead(A0) > blackblack) {
      motors.goToPoint({ motors.getPos().x + 1, motors.getPos().y }, 120);
    }
    x.x = motors.getPos().x;
    pos2 = { motors.getPos().x + need, motors.getPos().y };
    if (pos2.x < 100) first = pos2;
    else second = { pos2.x - (x.x - xStart.x), pos2.y };
  }
  goToPoint({ 45, 150 });
  while (analogRead(A0) < black && motors.getPos().x < 250) {
    motors.goToPoint({ motors.getPos().x + 1, motors.getPos().y }, 120);
    // Serial.println(motors.getPos().y);
  }
  if (analogRead(A0) > black) {
    xStart.x = motors.getPos().x;
    while (analogRead(A0) > blackblack) {
      motors.goToPoint({ motors.getPos().x + 1, motors.getPos().y }, 120);
    }
    x.x = motors.getPos().x;
    pos3 = { motors.getPos().x + need, motors.getPos().y };
    if (pos3.x < 100) first = pos3;
    else second = { pos3.x - (x.x - xStart.x), pos3.y };
  }
  drawDot(pos1);
  drawDot(pos2);
  drawDot(pos3);

  int centreX = (first.x + second.x) / 2;
  drawLine({ centreX, 10 }, { centreX, 112 });
}
void Paint::drawHurt(Point start, int koef, int speed = 200) {
  bool flag = 1;
  for (float theta = 0; theta < 2 * PI; theta += 0.02) {
    float x = koef * 16 * pow(sin(theta), 3);
    float y = koef * 13 * cos(theta) - koef * 5 * cos(2 * theta) - koef * 2 * cos(3 * theta) - koef * cos(4 * theta);

    motors.goToPoint({ start.x + x, start.y + y }, speed);
    if (flag) {
      downBrush();
      flag = 0;
    }
  }
  upBrush();
}

void Paint::drawLisa(Point start, int koef, int speed = 200) {
  bool flag = 1;
  for (float theta = 0; theta < 2 * PI; theta += 0.02) {
    float x = koef * 16 * sin(theta);
    float y = koef * 13 * cos(theta) - koef * 5 * cos(2 * theta) - koef * 2 * cos(3 * theta) - koef * cos(4 * theta);

    motors.goToPoint({ start.x + x, start.y + y }, speed);
    if (flag) {
      downBrush();
      flag = 0;
    }
  }
  upBrush();
}

void Paint::shtrixLine(Point start, int len, int lenBtw, int count, float angleDeg, int speed = 200) {
  float rad = angleDeg * M_PI / 180.0;

  float cosS = cos(rad);
  float sinN = sin(rad);

  motors.goToPoint(start, speed);

  for (int i = 0; i < count; i++) {
    Point end;
    end.x = start.x + len * cosS;
    end.y = start.y + len * sinN;
    drawLine(start, end, speed);
    start.x = end.x + lenBtw * cosS;
    start.y = end.y + lenBtw * sinN;
    motors.goToPoint(start, speed);
  }
}
void Paint::shtrixRect(Point start, int width, int height, int step, int speed) {
  float diagAngle = atan2(height, width);
  float cosA = cos(diagAngle);
  float sinA = sin(diagAngle);

  float diagLength = sqrt(width * width + height * height);

  Point center = { start.x + width / 2, start.y - height / 2 };

  for (float offset = -diagLength; offset <= diagLength; offset += step) {
    Point p1 = { center.x + offset * (-sinA), center.y + offset * cosA };
    Point p2 = { p1.x + diagLength * cosA, p1.y + diagLength * sinA };

    drawLine(p1, p2, speed);
  }
}

void Paint::sinus(int leny, int lenx, Point centre, float period) {
  drawLine({ centre.x, centre.y - leny }, { centre.x, centre.y + leny }, 200);
  drawLine({ centre.x, centre.y }, { centre.x + lenx, centre.y }, 110);
  bool flag = 1;

  for (float x = 0; x <= lenx; x += 1) {
    float rad = (x / lenx) * 2 * PI * period;

    float y = leny * sin(rad);

    motors.goToPoint({ centre.x + x, centre.y + y }, 110);
    if (flag) {
      downBrush();
      flag = 0;
    }
  }
  upBrush();
}

void Paint::cosinus(int leny, int lenx, Point centre, float period) {
  drawLine({ centre.x, centre.y - leny }, { centre.x, centre.y + leny }, 200);
  drawLine({ centre.x, centre.y }, { centre.x + lenx, centre.y }, 110);
  bool flag = 1;

  for (float x = 0; x <= lenx; x += 1) {
    float rad = (x / lenx) * 2 * PI * period;

    float y = leny * cos(rad);

    motors.goToPoint({ centre.x + x, centre.y + y }, 110);
    if (flag) {
      downBrush();
      flag = 0;
    }
  }
  upBrush();
}

void Paint::parabola(Point centre, int leny, int lenx, float a, float b, float c, int speed = 200) {
  drawLine({ centre.x, centre.y - leny }, { centre.x, centre.y + leny }, 200);
  drawLine({ centre.x - lenx, centre.y }, { centre.x + lenx, centre.y }, 110);

  float maxY = 0;
  for (float x = -lenx; x <= lenx; x += 1) {
    float y = a * x * x + b * x + c;
    if (abs(y) > maxY) maxY = abs(y);
  }
  float scale = leny / maxY;
  downBrush();
  for (float x = -lenx; x <= lenx; x += 1) {
    float y = a * x * x + b * x + c;
    int screenX = centre.x + x;
    int screenY = centre.y - y * scale;
    motors.goToPoint({ screenX, screenY }, speed);
  }
  upBrush();
}

void Paint::shtrixRectTwoCorns(Point topLeft, Point bottomRight, int step, int speed) {
  int w = bottomRight.x - topLeft.x;
  int h = topLeft.y - bottomRight.y;

  float diagAngle = atan2(h, w);
  float cosA = cos(diagAngle);
  float sinA = sin(diagAngle);
  float diagLen = sqrt(w * w + h * h);

  Point center = { topLeft.x + w / 2, topLeft.y - h / 2 };

  for (float off = -diagLen; off <= diagLen; off += step) {
    Point p1 = { center.x + off * (-sinA), center.y + off * cosA };
    Point p2 = { p1.x + diagLen * cosA, p1.y + diagLen * sinA };
    drawLine(p1, p2, speed);
  }
}
/////x = 16 * sin³(t)  Формула для сердца
////y = 13 * cos(t) - 5 * cos(2t) - 2 * cos(3t) - cos(4t)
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