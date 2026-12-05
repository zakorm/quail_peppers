#pragma once
#include "vex.h"
using namespace vex;
//PORTS

extern brain Brain;
extern controller Controller1;


//SENSORS
extern inertial inertial_sensor;
extern rotation rotation_forwards;
extern rotation rotation_arm;
extern bumper bottom_bumper;
extern distance claw_dist;


//MOTORS
extern motor left_front_drive;
extern motor left_back_drive;
extern motor_group leftDrive;

extern motor right_front_drive;
extern motor right_back_drive;
extern motor_group rightDrive;

extern motor liftLeft;
extern motor liftRight;
extern motor_group liftMotors;

extern motor toggleLeft;
extern motor toggleRight;
extern motor_group toggleMotors;


extern motor claw;