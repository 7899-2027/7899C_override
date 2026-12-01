#include "vex.h"
using namespace vex;

competition Competition;
brain Brain;
controller Controller1;

motor LeftFront(PORT7, ratio18_
1, true);
motor LeftBack(PORT10, ratio18_1, true);
motor RightFront(PORT9, ratio18_1, false);
motor RightBack(PORT8, ratio18_1, false);
motor_group LeftDrive(LeftFront, LeftBack);
motor_group RightDrive(RightFront, RightBack);
motor LeftArm(PORT5, ratio18_1, true);
motor RightArm(PORT6, ratio18_1, false);
motor Claw(PORT4, ratio18_1, false);

motor Toggle(PORT3, ratio18_1, false);

void flip(void)
{\
  Toggle.spinFor(forward, 180, degrees, false);
}

void pre_auton(void)
{
  LeftDrive.setStopping(brake);
  RightDrive.setStopping(brake);
  LeftArm.setStopping(hold);
  RightArm.setStopping(hold);
  Claw.setStopping(hold);
  Toggle.setStopping(hold);
  LeftFront.setMaxTorque(100, percent);
  LeftBack.setMaxTorque(100, percent);
  RightFront.setMaxTorque(100, percent);
  RightBack.setMaxTorque(100, percent);
  LeftArm.setMaxTorque(60, percent);
  RightArm.setMaxTorque(60, percent);
  Claw.setMaxTorque(50, percent);
}

void autonomous(void)
{
  LeftArm.spin(reverse, 40, percent);
  RightArm.spin(reverse, 40, percent);
  wait(1, sec);
  LeftArm.stop(hold);
  RightArm.stop(hold);
  LeftDrive.spin(forward, 22, percent);
  RightDrive.spin(forward, 22, percent);
  wait(1, sec);
  LeftDrive.stop(brake);
  RightDrive.stop(brake);
  wait(0.5, sec);
  LeftDrive.spin(reverse, 11, percent);
  RightDrive.spin(forward, 11, percent);
  wait(1.2, sec);
  LeftDrive.stop(brake);
  RightDrive.stop(brake);
  wait(0.2, sec);
  LeftDrive.spin(forward, 22, percent);
  RightDrive.spin(forward, 22, percent);
  wait(1, sec);
  LeftDrive.stop(brake);
  RightDrive.stop(brake);
  wait(0.2, sec);
  LeftArm.stop(brake);
  RightArm.stop(brake);
  wait(0.1, sec);
  LeftArm.spin(forward, 10, percent);
  RightArm.spin(forward, 10, percent);
  wait(0.5, sec);
  LeftArm.stop(hold);
  RightArm.stop(hold);
}

void usercontrol(void)
{
  while (true)
  {
    float speed = 0.5;
    int forwardVal = Controller1.Axis3.position() * speed;
    int turnVal = Controller1.Axis1.position() * speed;

    if (forwardVal > -5 && forwardVal < 5)
      forwardVal = 0;

    if (turnVal > -5 && turnVal < 5)
      turnVal = 0;

    int leftPower = forwardVal + turnVal;
    int rightPower = forwardVal - turnVal;

    // drift correction when the robot drives straight.
    if (turnVal == 0)
    {
      leftPower = (int)(leftPower * 0.85);
    }

    // arm- R1 raises, R2 lowers. Hold B to enable vertical drive compensation.
    if (Controller1.ButtonR1.pressing())
    {
      LeftArm.spin(forward, 40, percent);
      RightArm.spin(forward, 40, percent);

      if (Controller1.ButtonB.pressing())
      {
        LeftDrive.spin(forward, 13, percent);
        RightDrive.spin(forward, 13, percent);
      }
      else
      {
        LeftDrive.spin(forward, leftPower, percent);
        RightDrive.spin(forward, rightPower, percent);
      }
    }
    else if (Controller1.ButtonR2.pressing())
    {
      LeftArm.spin(reverse, 40, percent);
      RightArm.spin(reverse, 40, percent);

      if (Controller1.ButtonB.pressing())
      {
        LeftDrive.spin(reverse, 13, percent);
        RightDrive.spin(reverse, 13, percent);
      }
      else
      {
        LeftDrive.spin(forward, leftPower, percent);
        RightDrive.spin(forward, rightPower, percent);
      }
    }
    else
    {
      LeftArm.stop(hold);
      RightArm.stop(hold);
      LeftDrive.spin(forward, leftPower, percent);
      RightDrive.spin(forward, rightPower, percent);
    }

    // claw- L2 closes, L1 opens.
    if (Controller1.ButtonL1.pressing())
    {
      Claw.spin(forward, 30, percent);
    }
    else if (Controller1.ButtonL2.pressing())
    {
      Claw.spin(reverse, 30, percent);
    }
    else
    {
      Claw.stop(hold);
    }

    wait(20, msec);
  }
}

int main()
{
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);
  Controller1.ButtonA.pressed(flip);

  pre_auton();

  Brain.Screen.setFont(mono20);

  while (true)
  {
    Brain.Screen.clearLine(1);
    Brain.Screen.setCursor(1, 1);
    Brain.Screen.print("Left Arm:    %.0f F", LeftArm.temperature(fahrenheit));

    Brain.Screen.clearLine(2);
    Brain.Screen.setCursor(2, 1);
    Brain.Screen.print("Right Arm:   %.0f F", RightArm.temperature(fahrenheit));

    Brain.Screen.clearLine(3);
    Brain.Screen.setCursor(3, 1);
    Brain.Screen.print("Left Front:  %.0f F", LeftFront.temperature(fahrenheit));

    Brain.Screen.clearLine(4);
    Brain.Screen.setCursor(4, 1);
    Brain.Screen.print("Left Back:   %.0f F", LeftBack.temperature(fahrenheit));

    Brain.Screen.clearLine(5);
    Brain.Screen.setCursor(5, 1);
    Brain.Screen.print("Right Front: %.0f F", RightFront.temperature(fahrenheit));

    Brain.Screen.clearLine(6);
    Brain.Screen.setCursor(6, 1);
    Brain.Screen.print("Right Back:  %.0f F", RightBack.temperature(fahrenheit));

    Brain.Screen.clearLine(7);
    Brain.Screen.setCursor(7, 1);
    Brain.Screen.print("Claw:        %.0f F", Claw.temperature(fahrenheit));

    Brain.Screen.clearLine(8);
    Brain.Screen.setCursor(8, 1);
    Brain.Screen.print("Toggle:      %.0f F", Toggle.temperature(fahrenheit));

    wait(500, msec);
  }
}
