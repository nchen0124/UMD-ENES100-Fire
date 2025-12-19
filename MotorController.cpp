#line 1 "C:\\Users\\cornchip\\Documents\\Arduino\\ENES100_Robot\\MotorController.cpp"
#include "MotorController.h"

MotorController::MotorController(int fwdPin, int bkdPin, int PWMPin) {
  _fwdPin = fwdPin;
  _bkdPin = bkdPin;
  _PWMPin = PWMPin;
}

void MotorController::begin() {
  pinMode(_fwdPin, OUTPUT);
  pinMode(_bkdPin, OUTPUT);
  pinMode(_PWMPin, OUTPUT);

  _state = MotorStates::STOP;

  moveStop();
}

void MotorController::move(int PWM) {
  if (PWM > 0) {
    // Move Forward
    digitalWrite(_fwdPin, HIGH);
    digitalWrite(_bkdPin, LOW);

    _state = MotorStates::FORWARD;

    analogWrite(_PWMPin, constrain(PWM, 0, 255));
  } else if (PWM < 0) {
    // Move Backward
    digitalWrite(_fwdPin, LOW);
    digitalWrite(_bkdPin, HIGH);

    _state = MotorStates::BACKWARD;
    
    analogWrite(_PWMPin, constrain(-PWM, 0, 255));
  } else {
    // Stop
    moveStop();
  }
}

void MotorController::moveStop() {
  digitalWrite(_fwdPin, LOW);
  digitalWrite(_bkdPin, LOW);

  _state = MotorStates::STOP;

  analogWrite(_PWMPin, 0);
}

MotorStates MotorController::getState() {
  return _state;
}