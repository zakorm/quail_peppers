#include "vex.h"
#include "movement.hpp"
#include "PORTS.hpp"

using namespace vex;



competition Competition;



int liftVel = 0;
int toggleVel = 0;
bool speedToggle = false;

//CHANGING VARS

float move_mod = 0.8f;
float turn_mod = 0.75f;

//left:right * 2
float friction_ratio = 1.0f;






//Debug


void print_stuff() {
  while (true) {
    Brain.Screen.setCursor(1, 1);
    
    Brain.Screen.print(inertial_sensor.rotation(degrees));
    
  wait(5, msec);
  }
}









/*
=====================================
=====================================


HAT BLOCKS: WHEN STARTED, WHEN DRIVER, WHEN AUTON


=====================================
=====================================
*/





// "when started" hat block
int whenStarted1() {
  leftDrive.setVelocity(100, percent);
  rightDrive.setVelocity(100, percent);
  claw.setVelocity(100, percent);
  claw.setStopping(brakeType::hold);
  liftMotors.setVelocity(50, percent);
  liftMotors.setStopping(brakeType::hold);
  toggleMotors.setVelocity(75, percent);
  toggleMotors.setStopping(brakeType::hold);
  return 0;
}

// "when started" hat block
int whenStarted2() {
  inertial_sensor.startCalibration();
  waitUntil(!inertial_sensor.isCalibrating());
  Brain.Screen.print("done inertial");
  return 0;
}

int whenStarted3() {
 return 0;
}


/*
---------------------------------------------
AUTONOMOUS
---------------------------------------------
*/





int onauton_autoncontrol_0() {
  forward_simple(0.5f);
  backward_simple(1.0f);
  toggleMotors.spinFor(360, degrees);
  forward_simple(0.5f);
  return 0;
}



/*
---------------------------------------------
DRIVER CONTROL
---------------------------------------------
*/




// "when driver control" hat block
int ondriver_drivercontrol_0() {

  leftDrive.setVelocity(0, percent);
  rightDrive.setVelocity(0, percent);
  liftMotors.setVelocity(0, percent);
  claw.setVelocity(50, percent);
  toggleMotors.setVelocity(75, percent);

  leftDrive.spin(forward);
  rightDrive.spin(forward);
  liftMotors.spin(forward);
  // toggleMotors.spin(forward);

  //movement loop
  while (true) {
    leftDrive.setVelocity((Controller1.Axis3.position() * move_mod + Controller1.Axis1.position() * turn_mod) * friction_ratio, percent);
    rightDrive.setVelocity((Controller1.Axis3.position() * move_mod - Controller1.Axis1.position() * turn_mod) / friction_ratio, percent);
    liftMotors.setVelocity(liftVel, percent);
    // toggleMotors.setVelocity(toggleVel, percent);
  wait(5, msec);
  }
  return 0;
}

/*
---------------------------------------------
CONTROLLER BUTTONS
---------------------------------------------
*/

void onevent_Controller1ButtonL1_pressed_0() {
  liftVel += 50;
}

void onevent_Controller1ButtonL1_released_0() {
  liftVel -= 50;
}

void onevent_Controller1ButtonL2_pressed_0() {
  liftVel -= 50;
}

void onevent_Controller1ButtonL2_released_0() {
  liftVel += 50;
}





void onevent_Controller1ButtonR1_pressed_0() {
  // clawVel += 50;
  claw.spin(forward);
}

void onevent_Controller1ButtonR1_released_0() {
  // clawVel -= 50;
}

void onevent_Controller1ButtonR2_pressed_0() {
  // clawVel -= 50;
  claw.spin(reverse);
}

void onevent_Controller1ButtonR2_released_0() {
  // clawVel += 50;
}





void onevent_Controller1ButtonDown_pressed_0() {
  // toggleVel += 75;
}
void onevent_Controller1ButtonDown_released_0() {
  // toggleVel -= 75;
}
void onevent_Controller1ButtonRight_pressed_0() {
  // toggleVel -= 75;
  toggleMotors.spinFor(3180, degrees);
}
void onevent_Controller1ButtonRight_released_0() {
  // toggleVel += 75;
}



void onevent_Controller1ButtonUp_pressed_0() {

}

void onevent_Controller1ButtonLeft_pressed_0() {

}



void onevent_Controller1ButtonY_pressed_0() {
  if (speedToggle) {
    move_mod *= 4;
  } else {
    move_mod /= 4;
  }
  speedToggle = !speedToggle;
}


/*
=====================================
=====================================


NO-CODE ZONE: NO ROBOT CODE IN HERE


=====================================
=====================================
*/





void VEXcode_driver_task() {
  // Start the driver control tasks....
  task drive0(ondriver_drivercontrol_0);
  while(Competition.isDriverControl() && Competition.isEnabled()) {this_thread::sleep_for(10);}
  drive0.stop();
  return;
}

void VEXcode_auton_task() {
  // Start the auton control tasks....
  task auton0(onauton_autoncontrol_0);
  while(Competition.isAutonomous() && Competition.isEnabled()) {this_thread::sleep_for(10);}

  return;
}



//main




int main() {
  competition::bStopTasksBetweenModes = false;
  Competition.autonomous(VEXcode_auton_task);
  Competition.drivercontrol(VEXcode_driver_task);


  // register event handlers
  Controller1.ButtonL1.pressed(onevent_Controller1ButtonL1_pressed_0);
  Controller1.ButtonL2.pressed(onevent_Controller1ButtonL2_pressed_0);
  Controller1.ButtonL1.released(onevent_Controller1ButtonL1_released_0);
  Controller1.ButtonL2.released(onevent_Controller1ButtonL2_released_0);

  Controller1.ButtonR1.pressed(onevent_Controller1ButtonR1_pressed_0);
  Controller1.ButtonR2.pressed(onevent_Controller1ButtonR2_pressed_0);
  Controller1.ButtonR1.released(onevent_Controller1ButtonR1_released_0);
  Controller1.ButtonR2.released(onevent_Controller1ButtonR2_released_0);

  Controller1.ButtonDown.pressed(onevent_Controller1ButtonDown_pressed_0);
  Controller1.ButtonDown.released(onevent_Controller1ButtonDown_released_0);
  Controller1.ButtonRight.pressed(onevent_Controller1ButtonRight_pressed_0);
  Controller1.ButtonRight.released(onevent_Controller1ButtonRight_released_0);

  Controller1.ButtonLeft.pressed(onevent_Controller1ButtonLeft_pressed_0);
  Controller1.ButtonY.pressed(onevent_Controller1ButtonY_pressed_0);


  wait(15, msec);
  task ws1(whenStarted2);
  task ws2(whenStarted3);
  whenStarted1();
}