#include "allclass.h"

void Motor::goToPoint(Point pos, int maxSpeedX = 3000, int maxSpeedY = 31000) {
  targetPos = pos;

  long dx = labs(lround(stepsperone * ((targetPos.x - nowPos.x) / len)));
  long dy = labs(lround(stepsperone * ((targetPos.y - nowPos.y) / (12.15 * PI))));
  dy = lround((double)dy / 1.075);

  if (dx == 0 && dy == 0) return;

  if (targetPos.x - nowPos.x > 0) {
    digitalWrite(DIRPIN, FORWARD);
    digitalWrite(DIRPIN2, FORWARD2);
  } else {
    digitalWrite(DIRPIN, !FORWARD);
    digitalWrite(DIRPIN2, !FORWARD2);
  }

  if (targetPos.y - nowPos.y > 0) {
    digitalWrite(DIRPIN3, FORWARD);
  } else {
    digitalWrite(DIRPIN3, !FORWARD);
  }

  int tX = max(1000000 / min(maxSpeedX, 5000), 150);
  int tY = max(1000000 / min(maxSpeedY, 5000), 20);

  long sX = 0;
  long sY = 0;

  unsigned long lastX = micros();
  unsigned long lastY = micros();

  while (sX < dx || sY < dy) {
    unsigned long now = micros();

    if (sX < dx && now - lastX >= tX) {
      digitalWrite(STEPPIN, HIGH);
      digitalWrite(STEPPIN2, HIGH);
      delayMicroseconds(5);
      digitalWrite(STEPPIN, LOW);
      digitalWrite(STEPPIN2, LOW);
      sX++;
      lastX = now;
    }

    if (sY < dy && now - lastY >= tY) {
      digitalWrite(STEPPIN3, HIGH);
      delayMicroseconds(5);
      digitalWrite(STEPPIN3, LOW);
      sY++;
      lastY = now;
    }
  }

  nowPos = targetPos;
}

void Motor::setStart(Point set) {
  nowPos = set;
}

void Motor::StepperInit() {
  //enc.encinit();

  pinMode(DIRPIN, OUTPUT);
  pinMode(STEPPIN, OUTPUT);
  pinMode(DIRPIN2, OUTPUT);
  pinMode(STEPPIN2, OUTPUT);
  pinMode(DIRPIN3, OUTPUT);
  pinMode(STEPPIN3, OUTPUT);
}

Point Motor::getPos() {
  return nowPos;
}
