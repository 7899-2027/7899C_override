#include "vex.h"

using namespace vex;

competition Competition;
brain Brain;
controller Controller1;

<<<<<<< HEAD
motor LeftFront(PORT12, ratio18_1, true);
motor LeftBack(PORT20, ratio18_1, true);
motor RightFront(PORT9, ratio18_1, false);
motor RightBack(PORT1, ratio18_1, false);
motor_group LeftDrive(LeftFront, LeftBack);
motor_group RightDrive(RightFront, RightBack);

motor LeftArm(PORT8, ratio18_1, true);
motor RightArm(PORT13, ratio18_1, false);
motor_group ArmGroup(LeftArm, RightArm);

motor Claw(PORT11, ratio18_1, false); 



const double CLAW_HALF_OPEN_DEG = -25;
const double LIFT_UP_DEG = 370;
const double LIFT_UP_SPEED = 0.5;

void drive(float lspeed, float rspeed, int wt){
  LeftFront.spin(fwd, lspeed, percent);
  LeftBack.spin(fwd, lspeed, percent);
  RightFront.spin(fwd, rspeed, percent);
  RightBack.spin(fwd, rspeed, percent);
  wait(wt, msec);
}

void driveBrake(){
  LeftFront.stop(brake);
  RightFront.stop(brake);
  LeftBack.stop(brake);
  RightBack.stop(brake);
}

void inchDrive(int target, int speed){
  float x=0.0;
  LeftFront.setPosition(0.0, rev);
  
  if (target > 0){
    while (x < target){
      drive(speed, speed, 10);
      x=LeftFront.position(rev) * 3.1415926535 * 4.0;
    }
  }
  else {
    while (x > target){
      drive(-speed, -speed, 10);
      x=LeftFront.position(rev) * 3.1415926535 * 4.0;
    }
  }
  driveBrake();
}
=======
motor LeftFront(PORT10, ratio18_1, true);
motor LeftBack(PORT1, ratio18_1, true);
motor RightFront(PORT20, ratio18_1, false);
motor RightBack(PORT11, ratio18_1, false);
motor_group LeftDrive(LeftFront, LeftBack);
motor_group RightDrive(RightFront, RightBack);

motor LeftArm(PORT18, ratio18_1, true);
motor RightArm(PORT8, ratio18_1, false);
motor_group ArmGroup(LeftArm, RightArm);

motor Claw(PORT19, ratio18_1, false);

const double CLAW_HALF_OPEN_DEG = -25;
const double LIFT_UP_DEG = 370;
const double LIFT_UP_SPEED = 0.5;
>>>>>>> bf921dcf19439b7954de5571c791cb8b8767ffbe

void pre_auton(void) {
  LeftDrive.setStopping(brake);
  RightDrive.setStopping(brake);
  ArmGroup.setStopping(hold);
  Claw.setStopping(hold);

  LeftFront.setMaxTorque(100, percent);
  LeftBack.setMaxTorque(100, percent);
  RightFront.setMaxTorque(100, percent);
  RightBack.setMaxTorque(100, percent);
  ArmGroup.setMaxTorque(60, percent);
  Claw.setMaxTorque(50, percent);

  Claw.resetPosition();

  ArmGroup.resetPosition();
  
}

void autonomous(void) {
}

void usercontrol(void) {
  while (true) {
    float speed = 0.5;

    int forwardVal = Controller1.Axis3.position() * speed;
    int turnVal = Controller1.Axis1.position() * speed;

    if (forwardVal > -5 && forwardVal < 5) forwardVal = 0;
    if (turnVal > -5 && turnVal < 5) turnVal = 0;

    int leftPower = forwardVal + turnVal;
    int rightPower = forwardVal - turnVal;

    if (ArmGroup.position(degrees) > LIFT_UP_DEG)
    {
      leftPower = (int)(leftPower * LIFT_UP_SPEED);
      rightPower = (int)(rightPower * LIFT_UP_SPEED);
    }

    // arm, R1 up, R2 down. Hold B for vertical drive compensation
    if (Controller1.ButtonR1.pressing()) {
      ArmGroup.spin(forward, 40, percent);
      if (Controller1.ButtonB.pressing()) {
        leftPower = 13;
        rightPower = 13;
      }
    } else if (Controller1.ButtonR2.pressing()) {
      ArmGroup.spin(reverse, 40, percent);
      if (Controller1.ButtonB.pressing()) {
        leftPower = -13;
        rightPower = -13;
      }
    } else {
      ArmGroup.stop(hold);
    }

    LeftDrive.spin(forward, leftPower, percent);
    RightDrive.spin(forward, rightPower, percent);

    // claw, L2 opens up to 10 degrees max, L1 closes
    if (Controller1.ButtonL2.pressing() && Claw.position(degrees) > CLAW_HALF_OPEN_DEG) {
        Claw.spin(reverse, 30, percent);
    } else if (Controller1.ButtonL1.pressing()) {
      Claw.spin(forward, 30, percent);
    } else {
      Claw.stop(hold);
    }

    wait(20, msec);
  }
}

int main() {
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);
  pre_auton();

  Brain.Screen.setFont(mono20);
  while (true) {
    Brain.Screen.clearLine(1);
    Brain.Screen.setCursor(1, 1);
    Brain.Screen.print("Left Arm: %.0f F", LeftArm.temperature(fahrenheit));

    Brain.Screen.clearLine(2);
    Brain.Screen.setCursor(2, 1);
    Brain.Screen.print("Right Arm: %.0f F", RightArm.temperature(fahrenheit));

    Brain.Screen.clearLine(3);
    Brain.Screen.setCursor(3, 1);
    Brain.Screen.print("Left Front: %.0f F", LeftFront.temperature(fahrenheit));

    Brain.Screen.clearLine(4);
    Brain.Screen.setCursor(4, 1);
    Brain.Screen.print("Left Back: %.0f F", LeftBack.temperature(fahrenheit));

    Brain.Screen.clearLine(5);
    Brain.Screen.setCursor(5, 1);
    Brain.Screen.print("Right Front: %.0f F", RightFront.temperature(fahrenheit));

    Brain.Screen.clearLine(6);
    Brain.Screen.setCursor(6, 1);
    Brain.Screen.print("Right Back: %.0f F", RightBack.temperature(fahrenheit));

    Brain.Screen.clearLine(7);
    Brain.Screen.setCursor(7, 1);
    Brain.Screen.print("Claw: %.0f F", Claw.temperature(fahrenheit));

    Brain.Screen.printAt(1, 200, "Claw Angle: %.1f deg   ", Claw.position(degrees));

    Brain.Screen.clearLine(9);
    Brain.Screen.setCursor(9, 1);
    Brain.Screen.print("Arm pos :     %.0f deg", ArmGroup.position(degrees));

    wait(500, msec);
  }
}