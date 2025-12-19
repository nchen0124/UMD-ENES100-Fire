#include "Enes100.h"
#include "MotorController.h"
#include <PID_v1.h>

/*
Interrupt pins: 2, 3, 18, 19, 20, 21
PWM pins: 2 through 13, and 44, 45, and 46
WIFI module pins: 10, 11, 12, 13, 14, 15, 50, 51, 52, 53, A8 (62), A9 (63), A10 (64), A11 (65), A12 (66), A13 (67), A14 (68), A15 (69)
Reserved by serial: 0(RX), 1(TX)
*/

/*
ENES100 functions:
Enes100.isConnected()
Enes100.print(MESSAGE)
Enes100.println(MESSAGE)

Enes100.getX()
Enes100.getY()
Enes100.getTheta()
Enes100.isVisible()

Enes100.mission(NUM_CANDLES, i); i is an integer (0, 1, 2, 3, 4, 5)
Enes100.mission(TOPOGRAPHY, TOP_A);
Enes100.mission(TOPOGRAPHY, TOP_B);
Enes100.mission(TOPOGRAPHY, TOP_C);
*/

//TODO: Temporary pin assignments, fix once robot design is finalized
const int FrontLeftFwd = 50;
const int FrontLeftBkd = 51;
const int FrontLeftPWM = 5;

const int FrontRightFwd = 22;
const int FrontRightBkd = 23;
const int FrontRightPWM = 2;

const int BackLeftFwd = 48;
const int BackLeftBkd = 49;
const int BackLeftPWM = 4;

const int BackRightFwd = 24;
const int BackRightBkd = 25;
const int BackRightPWM = 3;

const int fanPin = 6;

const int wifiModuleTX = 11;
const int wifiModuleRX = 10;

const int thermistorA = A0;
const int thermistorB = A1;
const int thermistorC = A2;
const int thermistorD = A3;

const int ultrasonicSensorTrig = 13;
const int ultrasonicSensorEcho = 12;

const int limitSwitchL = 9;
const int limitSwitchR = 8;

int motorSpeed = 140;
const int strafeSpeed = 200;

const float angleTolerance = 0.05;
const float distanceTolerance = 0.01;

MotorController FrontLeftMotor{ FrontLeftFwd, FrontLeftBkd, FrontLeftPWM };
MotorController FrontRightMotor{ FrontRightFwd, FrontRightBkd, FrontRightPWM };
MotorController BackLeftMotor{ BackLeftFwd, BackLeftBkd, BackLeftPWM };
MotorController BackRightMotor{ BackRightFwd, BackRightBkd, BackRightPWM };

int thermisterSetpoints[4];

void setup() {
  FrontLeftMotor.begin();

  FrontRightMotor.begin();

  BackLeftMotor.begin();

  BackRightMotor.begin();

  pinMode(fanPin, OUTPUT);

  pinMode(ultrasonicSensorTrig, OUTPUT);
  pinMode(ultrasonicSensorEcho, INPUT);

  pinMode(limitSwitchL, INPUT_PULLUP);
  pinMode(limitSwitchR, INPUT_PULLUP);

  //digitalWrite(fanPin, HIGH);

  Enes100.begin("It's Lit", FIRE, 67, 1120, wifiModuleTX, wifiModuleRX);
  Serial.begin(9600);

  /*
  while (true) {
    Serial.println("============================");
    Serial.println(digitalRead(limitSwitchL));
    Serial.println(digitalRead(limitSwitchR));
    Serial.println(char(detectTopo() + 'A'));
    delay(500);
  }
  */
  /*
  while (true) {
    Serial.println("============================================================");
    Serial.print("A:");
    Serial.println(analogRead(thermistorA));
    Serial.print("B:");
    Serial.println(analogRead(thermistorB));
    Serial.print("C:");
    Serial.println(analogRead(thermistorC));
    Serial.print("D:");
    Serial.println(analogRead(thermistorD));
    delay(500);
  }
  */

  thermisterSetpoints[0] = analogRead(thermistorA);
  thermisterSetpoints[1] = analogRead(thermistorB);
  thermisterSetpoints[2] = analogRead(thermistorC);
  thermisterSetpoints[3] = analogRead(thermistorD);

  delay(1000);
  Enes100.getX();
  Enes100.getY();
  Enes100.getTheta();
  delay(500);
  Enes100.getX();
  Enes100.getY();
  Enes100.getTheta();
}

bool obstacles[3][2];

int detectTopo() {
  if (digitalRead(limitSwitchL) == LOW) {
    if (digitalRead(limitSwitchR) == LOW) {
      return TOP_B;
    } else {
      return -1;
    }
  } else {
    if (digitalRead(limitSwitchR) == LOW) {
      return TOP_C;
    } else {
      return TOP_A;
    }
  }
}

int detectFlames() {
  int thermisterResults[4] = { analogRead(thermistorA), analogRead(thermistorB), analogRead(thermistorC), analogRead(thermistorD) };
  int count = 1;  //Middle flame is always lit

  for (int i = 0; i < 4; i++) {
    if (thermisterResults[i] > thermisterSetpoints[i] + 50) {
      count++;
    }
  }

  return count;
}

float detectDistance() {
  digitalWrite(ultrasonicSensorTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(ultrasonicSensorTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(ultrasonicSensorTrig, LOW);

  unsigned long duration = pulseIn(ultrasonicSensorEcho, HIGH);

  float distance = (duration * 0.0343f) / 2;

  Enes100.print("Distance: ");
  Enes100.print(distance);
  Enes100.println(" cm");

  return (distance);
}

void moveForwardBackward(int PWM, String message) {
  Enes100.print(message);
  Enes100.println(millis());
  FrontLeftMotor.move(PWM);
  FrontRightMotor.move(PWM);
  BackLeftMotor.move(PWM);
  BackRightMotor.move(PWM);
}

void turnLeft(int PWM, String message) {
  Enes100.print(message);
  Enes100.println(millis());
  FrontLeftMotor.move(-PWM);
  FrontRightMotor.move(PWM);
  BackLeftMotor.move(-PWM);
  BackRightMotor.move(PWM);
}

void turnRight(int PWM, String message) {
  Enes100.print(message);
  Enes100.println(millis());
  FrontLeftMotor.move(PWM);
  FrontRightMotor.move(-PWM);
  BackLeftMotor.move(PWM);
  BackRightMotor.move(-PWM);
}

void strafeRight(int PWM, String message) {
  Enes100.print(message);
  Enes100.println(millis());
  FrontLeftMotor.move(PWM);
  FrontRightMotor.move(-PWM);
  BackLeftMotor.move(-PWM);
  BackRightMotor.move(PWM);
}

void strafeLeft(int PWM, String message) {
  Enes100.print(message);
  Enes100.println(millis());
  FrontLeftMotor.move(-PWM);
  FrontRightMotor.move(PWM);
  BackLeftMotor.move(PWM);
  BackRightMotor.move(-PWM);
}

void stop() {
  FrontLeftMotor.moveStop();
  FrontRightMotor.moveStop();
  BackLeftMotor.moveStop();
  BackRightMotor.moveStop();
}

enum RobotStates {
  START,
  TURNTOOBJECTIVENORTH,
  TURNTOOBJECTIVESOUTH,
  MOVETOOBJECTIVENORTH,
  MOVETOOBJECTIVESOUTH,
  DETECTMISSION,
  EXTINGUISHFIRE,
  DETECTOBSTACLES,
  NAVIGATEOBSTACLES,
  GOTOEND,
  END
};

RobotStates robotState = RobotStates::START;

int obstaclesAvoided = 0;

void loop() {
  float xPos = Enes100.getX();
  float yPos = Enes100.getY();
  float theta = Enes100.getTheta();

  switch (robotState) {
    case RobotStates::START:
      delay(1000);

      if (yPos < 1) {
        robotState = MOVETOOBJECTIVENORTH;
        Enes100.println("Detected starting pos is south, turning north");
        Enes100.println(yPos);
      } else {
        robotState = MOVETOOBJECTIVESOUTH;
        Enes100.println("Detected starting pos is north, turning south");
        Enes100.println(yPos);
      }
      break;
    case RobotStates::MOVETOOBJECTIVENORTH:
      if (theta < HALF_PI - angleTolerance) {
        turnLeft(motorSpeed, "North Turining left");
      } else if (theta > HALF_PI + angleTolerance) {
        turnRight(motorSpeed, "North Turning right");
      } else if (xPos < 0.28 - distanceTolerance) {
        strafeRight(strafeSpeed, "North Strafe right");
      } else if (xPos > 0.28 + distanceTolerance) {
        strafeLeft(strafeSpeed, "North Strafe left");
      } else if (yPos < 1.3) {
        moveForwardBackward(motorSpeed, "North move forward");
      } else {
        stop();
        robotState = RobotStates::DETECTMISSION;
      }
      break;
    case RobotStates::MOVETOOBJECTIVESOUTH:
      if (theta < -HALF_PI - angleTolerance) {
        turnLeft(motorSpeed, "South Turining left");
      } else if (theta > -HALF_PI + angleTolerance) {
        turnRight(motorSpeed, "South Turning right");
      } else if (xPos < 0.28 - distanceTolerance) {
        strafeLeft(strafeSpeed, "South Strafe left");
      } else if (xPos > 0.28 + distanceTolerance) {
        strafeRight(strafeSpeed, "South Strafe right");
      } else if (yPos > 0.6) {
        moveForwardBackward(motorSpeed, "Moving forward");
      } else {
        stop();
        robotState = RobotStates::DETECTMISSION;
      }
      break;
    case RobotStates::DETECTMISSION:
      moveForwardBackward(motorSpeed, "Moving forward");

      delay(1500);

      stop();
      delay(500);
      Enes100.mission(TOPOGRAPHY, detectTopo());

      delay(15000);
      Enes100.mission(NUM_CANDLES, detectFlames());
      robotState = RobotStates::EXTINGUISHFIRE;
      break;
    case RobotStates::EXTINGUISHFIRE:
      digitalWrite(fanPin, HIGH);
      delay(10000);
      digitalWrite(fanPin, LOW);
      robotState = RobotStates::DETECTOBSTACLES;

      moveForwardBackward(-motorSpeed, "Reversing from mission location");

      delay(1000);
      stop();
      break;
    case RobotStates::DETECTOBSTACLES:
      /*
      if (theta < 0 - angleTolerance) {
        turnLeft(motorSpeed, "Detect Turining left");
      } else if (theta > 0 + angleTolerance) {
        turnRight(motorSpeed, "Detect Turning right");
      } else if (xPos < 0.95 - distanceTolerance) {
        moveForwardBackward(motorSpeed, "Detect move forward");
      } else if (xPos > 0.95 + distanceTolerance) {
        moveForwardBackward(-motorSpeed, "Detect move backward");
      } else {
        int position;
        for (int i = 0; i < 3; i++) {
          if (!(obstacles[i][0] || obstacles[i][1])) {
            position = i + 1;
            break;
          }
        }

        if (yPos < 0.25 + 0.5 * position - distanceTolerance) {
          strafeLeft(strafeSpeed, "Detect strafe left");
        } else if (yPos > 0.25 + 0.5 * position + distanceTolerance) {
          strafeRight(strafeSpeed, "Detect strafe right");
        } else {
          stop();
          Enes100.println("Detecting distance");
          delay(500);

          float distance = detectDistance();

          if (distance > 170) {
            obstacles[position - 1][1] = true;
          } else {
            obstacles[position - 1][0] = true;
          }

          delay(500);

          if (position == 3) {
            robotState = RobotStates::NAVIGATEOBSTACLES;
          }
        }
      }
      */

      robotState = RobotStates::NAVIGATEOBSTACLES;
      break;
    case RobotStates::NAVIGATEOBSTACLES:
      /*
      if (theta < 0 - angleTolerance) {
        turnLeft(motorSpeed, "Navigate Turining left");
      } else if (theta > 0 + angleTolerance) {
        turnRight(motorSpeed, "Navigate Turning right");
      } else {
        int position;
        for (int i = 0; i < 3; i++) {
          if (!(obstacles[i][obstaclesAvoided])) {
            position = i + 1;
            break;
          }
        }

        if (xPos < 0.95 + obstaclesAvoided * 0.8 - distanceTolerance) {
          moveForwardBackward(motorSpeed, "Navigate move forward");
        } else if (xPos > 0.95 + obstaclesAvoided * 0.8 + distanceTolerance) {
          moveForwardBackward(-motorSpeed, "Navigate move backward");
        } else if (yPos < 0.25 + 0.5 * position - distanceTolerance) {
          strafeLeft(strafeSpeed, "Navigate strafe left");
        } else if (yPos > 0.25 + 0.5 * position + distanceTolerance) {
          strafeRight(strafeSpeed, "Navigate strafe right");
        } else {
          obstaclesAvoided += 1;
          while (xPos < 0.95 + obstaclesAvoided * 0.8 - distanceTolerance) {
            moveForwardBackward(motorSpeed, "Lined up, moving forward");
            delay(50);
            stop();
            delay(50);
          }

          stop();

          if (obstaclesAvoided > 1) {
            robotState = RobotStates::GOTOEND;
          }
        }
        */
      if (theta < 0 - angleTolerance) {
        turnLeft(motorSpeed, "Navigate Turining left");
      } else if (theta > 0 + angleTolerance) {
        turnRight(motorSpeed, "Navigate Turning right");
      } else if (xPos < 0.8) {
        moveForwardBackward(motorSpeed, "Navigate move forward");
      } else if (yPos < 2.0) {
        strafeLeft(strafeSpeed, "Navigate strafe left");
      } else {
        if (xPos > 3.0) {
          robotState = RobotStates::GOTOEND;
        } else {
          moveForwardBackward(255, "Navigate move forward");
          delay(50);
          strafeLeft(strafeSpeed, "Navigate strafe left");
        }
      }
      break;
    case RobotStates::GOTOEND:
      if (theta < 0 - angleTolerance) {
        turnLeft(motorSpeed, "End Turining left");
      } else if (theta > 0 + angleTolerance) {
        turnRight(motorSpeed, "End Turning right");
      }else if (xPos > 3.1 + distanceTolerance || !Enes100.isConnected()) {
        moveForwardBackward(-motorSpeed, "End move backward");
      } else if (yPos < 1.5 - distanceTolerance) {
        strafeLeft(strafeSpeed, "End strafe left");
      } else if (yPos > 1.5 + distanceTolerance) {
        strafeRight(strafeSpeed, "End strafe right");
      } else {
        robotState = RobotStates::END;
      }
      break;
    case RobotStates::END:
      moveForwardBackward(motorSpeed, "Go to end");
      break;
  }

  if (robotState == RobotStates::START || robotState == RobotStates::TURNTOOBJECTIVENORTH || robotState == RobotStates::TURNTOOBJECTIVESOUTH || robotState == RobotStates::MOVETOOBJECTIVENORTH || robotState == RobotStates::MOVETOOBJECTIVESOUTH) {
    delay(45);
    stop();
    delay(55);
    motorSpeed = 140;
  } else {
    delay(45);
    stop();
    delay(5);
    motorSpeed = 110;
  }
}