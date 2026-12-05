#include "PORTS.hpp"

//PORTS CHANGE

brain Brain;
controller Controller1;


//SENSORS

inertial inertial_sensor(PORT15);
rotation rotation_forwards(PORT20);
rotation rotation_arm(PORT20);
bumper bottom_bumper(Brain.ThreeWirePort.C);
distance claw_dist(PORT20);

//MOTORS

motor left_front_drive(PORT6, true);
motor left_back_drive(PORT5, true);
motor_group leftDrive(left_front_drive, left_back_drive);

motor right_front_drive(PORT8);
motor right_back_drive(PORT3);
motor_group rightDrive(right_front_drive, right_back_drive);


motor liftLeft(PORT12);
motor liftRight(PORT17, true);
motor_group liftMotors(liftLeft, liftRight);

motor toggleLeft(PORT13, true);
motor toggleRight(PORT14);
motor_group toggleMotors(toggleLeft, toggleRight);

motor claw(PORT9, true);