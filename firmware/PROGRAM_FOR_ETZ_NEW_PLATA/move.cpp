#include "allclass.h"

void Motor::goToPoint(Point pos, int maxSpeedX = 150, int maxSpeedY = 200) {
  maxSpeedX = abs(round(stepsperone * (maxSpeedX / len)));
  maxSpeedY = abs(round(stepsperone * (maxSpeedY / (12.15 * PI))));
  maxSpeedY = round(double(maxSpeedY) / 1.075);
  targetPos = pos;

  float dxmm = targetPos.x - nowPos.x;
  float dymm = targetPos.y - nowPos.y;

  long distance = labs(lround(stepsperone * (dxmm / len)));
  long ydist = labs(lround(stepsperone * (dymm / (12.15 * PI))));
  ydist = lround((double)ydist / 1.075);

  if (distance == 0 && ydist == 0)
    return;

  if (dxmm > 0) {
    digitalWrite(DIRPIN, FORWARD);
    digitalWrite(DIRPIN2, FORWARD2);
  } else {
    digitalWrite(DIRPIN, !FORWARD);
    digitalWrite(DIRPIN2, !FORWARD2);
  }

  if (dymm > 0)
    digitalWrite(DIRPIN3, !FORWARD);
  else
    digitalWrite(DIRPIN3, FORWARD);

  long dx = distance;
  long dy = ydist;

  long err = dx - dy;
  long e2;

  long stepsGo = 0;
  long stepsGoY = 0;

  int minDelay = 1000000 / maxSpeedX;
  if (minDelay < 120) minDelay = 120;
  int startDelay = 900;
  int accel = 5;

  long accelSteps = dx / 4;
  long decelStart = dx - accelSteps;
  int currentDelay;

  unsigned long lastStep = micros();

  while (stepsGo < dx || stepsGoY < dy) {
    unsigned long now = micros();

    if (stepsGo < accelSteps) {
      currentDelay = startDelay - (accel * stepsGo);
    } else if (stepsGo > decelStart) {
      currentDelay = minDelay + (accel * (stepsGo - decelStart));
    } else {
      currentDelay = minDelay;
    }

    if (currentDelay < minDelay) currentDelay = minDelay;
    if (currentDelay > startDelay) currentDelay = startDelay;

    if (now - lastStep >= currentDelay) {
      bool stepX = false;
      bool stepY = false;

      e2 = 2 * err;

      if (e2 > -dy && stepsGo < dx) {
        err -= dy;
        stepX = true;
        stepsGo++;
      }

      if (e2 < dx && stepsGoY < dy) {
        err += dx;
        stepY = true;
        stepsGoY++;
      }

      if (stepX) {
        digitalWrite(STEPPIN, HIGH);
        digitalWrite(STEPPIN2, HIGH);
      }

      if (stepY) {
        digitalWrite(STEPPIN3, HIGH);
      }

      delayMicroseconds(currentDelay);

      if (stepX) {
        digitalWrite(STEPPIN, LOW);
        digitalWrite(STEPPIN2, LOW);
      }

      if (stepY) {
        digitalWrite(STEPPIN3, LOW);
      }

      lastStep = now;
    }
  }

  nowPos = targetPos;
}

void Motor::goToPointSlow(Point pos, int maxSpeed = 250) {
  maxSpeedX = abs(round(stepsperone * (maxSpeedX / len)));
  maxSpeedY = abs(round(stepsperone * (maxSpeedY / (12.15 * PI))));
  maxSpeedY = round(double(maxSpeedY) / 1.075);
  targetPos = pos;

  float dxmm = targetPos.x - nowPos.x;
  float dymm = targetPos.y - nowPos.y;

  long distance = labs(lround(stepsperone * (dxmm / len)));
  long ydist = labs(lround(stepsperone * (dymm / (12.15 * PI))));
  ydist = lround((double)ydist / 1.075);

  if (distance == 0 && ydist == 0)
    return;

  if (dxmm > 0) {
    digitalWrite(DIRPIN, FORWARD);
    digitalWrite(DIRPIN2, FORWARD2);
  } else {
    digitalWrite(DIRPIN, !FORWARD);
    digitalWrite(DIRPIN2, !FORWARD2);
  }

  if (dymm > 0)
    digitalWrite(DIRPIN3, FORWARD);
  else
    digitalWrite(DIRPIN3, !FORWARD);

  long dx = distance;
  long dy = ydist;

  long err = dx - dy;
  long e2;

  long stepsGo = 0;
  long stepsGoY = 0;

  int timestep = 1000000 / maxSpeed;
  if (timestep < 120) timestep = 120;

  while (stepsGo < dx || stepsGoY < dy) {

    bool stepX = false;
    bool stepY = false;

    e2 = 2 * err;

    if (e2 > -dy && stepsGo < dx) {
      err -= dy;
      stepX = true;
      stepsGo++;
    }

    if (e2 < dx && stepsGoY < dy) {
      err += dx;
      stepY = true;
      stepsGoY++;
    }

    if (stepX) {
      digitalWrite(STEPPIN, HIGH);
      digitalWrite(STEPPIN2, HIGH);
    }

    if (stepY) {
      digitalWrite(STEPPIN3, HIGH);
    }

    delayMicroseconds(timestep);

    if (stepX) {
      digitalWrite(STEPPIN, LOW);
      digitalWrite(STEPPIN2, LOW);
    }

    if (stepY) {
      digitalWrite(STEPPIN3, LOW);
    }

    delayMicroseconds(timestep);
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
