#line 1 "C:\\Users\\cornchip\\Documents\\Arduino\\ENES100_Robot\\MotorController.h"
#ifndef MOTORCONTROLLER_H
#define MOTORCONTROLLER_H

#include <Arduino.h>

enum MotorStates {
  FORWARD,
  BACKWARD,
  STOP
};

class MotorController {
public:
  MotorController(int fwdPin, int bkdPin, int PWMPin);

  void begin();
  void move(int PWM); // Replaces moveForward and moveBackward
  void moveStop();

  MotorStates getState();

private:
  // Member variable declarations
  int _fwdPin;
  int _bkdPin;
  int _PWMPin;

  MotorStates _state;
};

#endif  // MOTORCONTROLLER_H