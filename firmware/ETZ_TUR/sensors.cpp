#include <string.h>
#include "HardwareSerial.h"
#include "Arduino.h"
#include "allclass.h"
//////////////////
uint8_t getCRC8(uint8_t* data, uint8_t len) {
  uint8_t crc = 0x00;
  for (uint8_t i = 0; i < len; i++) {
    crc ^= data[i];
  }
  return crc;
}

float fmap(float x, float in_min, float in_max, float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

//////////////////////////
void Sensors::initSensors() {
  pinMode(pinLeft, INPUT);
  pinMode(pinRight, INPUT);
  pinMode(pinEnd, INPUT_PULLUP);
}

void Sensors::calibr(Motor& c) {
  digitalWrite(34, 1);
  int wl = 1023, wr = 1023, bl = 0, br = 0;
  while (c.getPos().x < 150) {
    c.goToPoint({ c.getPos().x + 1, 0 }, 2000);
    int leftS = analogRead(pinLeft);
    int rightS = analogRead(pinRight);
    if (leftS > bl)
      bl = leftS;
    if (rightS > br)
      br = rightS;
    if (leftS < wl)
      wl = leftS;
    if (rightS < wr)
      wr = rightS;
  }
  digitalWrite(34, 0);
  delay(200);
  digitalWrite(34, 1);
  while (digitalRead(26))
    ;
  EEPROM.write(0, (((wl + bl) / 2)) / 4);
  EEPROM.write(1, (((wr + br) / 2)) / 4);
  digitalWrite(34, 0);
}

void Sensors::yCalibr(Motor& c) {
  //c.goToPoint({20, c.getPos().y}, 2500);
  digitalWrite(34, 1);
  int xpos = c.getPos().x;
  while (digitalRead(pinEnd)) {
    c.goToPoint({ xpos, c.getPos().y - 1 }, 2500);
  }
  digitalWrite(34, 0);
  delay(200);
  digitalWrite(34, 1);
}

bool Sensors::ishereblack() {
  if (analogRead(pinLeft) > blackblack) {
    return 1;
  }
  return 0;
}

void Sensors::newpos() {
  EEPROM.write(2, analogRead(pinLeft) / 4);
  EEPROM.write(3, analogRead(pinRight) / 4);
}

TWOFLOAT Sensors::give_data_number() {
  FloatConverter temp, temp2;
  TWOFLOAT twofloats;
  twofloats.y1 = -9.0;
  twofloats.y2 = -9.0;
  uint8_t len;
  if (Serial3.available() >= 7) {
    if (Serial3.read() == 0xFF) {
      len = Serial3.read();

      if (len == 0) {
        return twofloats;
      } else
        for (int i = 0; i < 4; i++)
          temp.b[i] = Serial3.read();

      if (len == 8)
        for (int i = 0; i < 4; i++)
          temp2.b[i] = Serial3.read();

      uint8_t receivedCRC = Serial3.read();

      uint8_t crc = 0;
      for (int i = 0; i < 4; i++) crc ^= temp.b[i];
      for (int i = 0; i < 4; i++) crc ^= temp2.b[i];
      if (crc == receivedCRC) {
        twofloats.y1 = temp.f;
        twofloats.y2 = temp2.f;
        // Serial.println(temp.f);
        // Serial.println(temp2.f);
      }
      return twofloats;
    }
  }
}

void Sensors::writeUart(float value) {
  FloatConverter value2;
  value2.f = value;
  Serial3.write(0xAA);
  Serial3.write(0xBB);
  //if(Serial3.available()) Serial.println(Serial3.read());
  Serial3.write(value2.b, 4);
  Serial3.write(getCRC8(value2.b, 4));
}

void Sensors::data_four_num() {
}

float Sensors::outVoltage()
{
  return fmap(analogRead(A7), 0, 980, 0.0, 16.8);
}