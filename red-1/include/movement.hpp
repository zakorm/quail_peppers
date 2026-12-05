#pragma once
#include "vex.h"
#include "PORTS.hpp"



/*
--------------------------------------------------------------------------------
--------------------------------------------------------------------------------
--------------------------------------------------------------------------------


NO-SENSOR VERSION


--------------------------------------------------------------------------------
--------------------------------------------------------------------------------
--------------------------------------------------------------------------------
*/

void forward_simple(float dist) {
  leftDrive.spinFor(forward, dist, turns, false);
  rightDrive.spinFor(forward, dist, turns, true);
}

void backward_simple(float dist) {
  leftDrive.spinFor(reverse, dist, turns, false);
  rightDrive.spinFor(reverse, dist, turns, true);
}

void left_simple(float dist) {
  leftDrive.spinFor(reverse, dist, turns, false);
  rightDrive.spinFor(forward, dist, turns, true);
}

void right_simple(float dist) {
  leftDrive.spinFor(forward, dist, turns, false);
  rightDrive.spinFor(reverse, dist, turns, true);
}


/*
--------------------------------------------------------------------------------
--------------------------------------------------------------------------------
--------------------------------------------------------------------------------


PID VERSION


--------------------------------------------------------------------------------
--------------------------------------------------------------------------------
--------------------------------------------------------------------------------
*/


// normal speed gradient
float Kp = 0.25f;
// wait...
float Ki = 0.0f;
// ratio/sensitivity
float Kd = 0.25f;

int max_speed = 27;

int min_speed = 1;



// User defined function
void turn_right_distance(double turn_right_distance__distance) {

  inertial_sensor.setRotation(0.0, degrees);
  float error = turn_right_distance__distance - inertial_sensor.rotation(degrees);
  float Integral = error;
  float Previous_error = 0.0;

    leftDrive.spin(forward);
    rightDrive.spin(forward);

  while ((fabs(error) > 0.5)) {
    
    
    error = turn_right_distance__distance - inertial_sensor.rotation(degrees);
    Integral = Integral * error;

    float Deriviative = error - Previous_error;
    float Rotation_correction = Kp * error + Ki * Integral + Kd * Deriviative;


    if (Rotation_correction > max_speed) {
      leftDrive.setVelocity(max_speed, percent);
      rightDrive.setVelocity(-max_speed, percent);
    } else if (Rotation_correction < min_speed) {
      leftDrive.setVelocity(min_speed, percent);
      rightDrive.setVelocity(-min_speed, percent);
    } else {
      leftDrive.setVelocity(Rotation_correction, percent);
      rightDrive.setVelocity(-Rotation_correction, percent);
    }
    
    Previous_error = error;

  wait(5, msec);
  }
  leftDrive.stop();
  rightDrive.stop();
}


// User defined function
void turn_left_distance(double turn_left_distance__distance) {
  inertial_sensor.setRotation(0.0, degrees);

  float error = turn_left_distance__distance + inertial_sensor.rotation(degrees);
  float Integral = 0.0f;
  float Previous_error = 0.0f;

  leftDrive.spin(forward);
  rightDrive.spin(forward);
  while ((fabs(error) > 0.5f)) {

    error = turn_left_distance__distance + inertial_sensor.rotation(degrees);
    Integral = Integral * error;

    float Deriviative = error - Previous_error;
    float Rotation_correction = Kp * error + Ki * Integral + Kd * Deriviative;
    
    if (Rotation_correction > max_speed) {
      leftDrive.setVelocity(-max_speed, percent);
      rightDrive.setVelocity(max_speed, percent);
    } else if (Rotation_correction < min_speed) {
      leftDrive.setVelocity(-min_speed, percent);
      rightDrive.setVelocity(min_speed, percent);
    } else {
      leftDrive.setVelocity(-Rotation_correction, percent);
      rightDrive.setVelocity(Rotation_correction, percent);
    }
    Previous_error = error;
  wait(5, msec);
  }
  leftDrive.stop();
  rightDrive.stop();
}










void Forward_distance(double Forward_distance__distance) {
  leftDrive.setPosition(0.0f, degrees);
  rightDrive.setPosition(0.0f, degrees);
  inertial_sensor.setRotation(0.0f, degrees);

  float error = Forward_distance__distance - rotation_forwards.position(degrees);
  float Integral = 0.0f;
  float Previous_error = 0.0f;

  leftDrive.spin(forward);
  rightDrive.spin(forward);

  while (((leftDrive.position(degrees) + rightDrive.position(degrees)) / 2.0 < Forward_distance__distance)) {

    error = Forward_distance__distance - rotation_forwards.position(degrees);
    Integral = Integral * error;

    float Deriviative = error - Previous_error;
    float Rotation_correction = Kp * error + Ki * Integral + Kd * Deriviative;

    //upper bound
    if (error > max_speed) {
      leftDrive.setVelocity(max_speed, percent);
      rightDrive.setVelocity(max_speed, percent);
    }

    //lower bound
    else if (error < min_speed) {
      leftDrive.setVelocity(min_speed, percent);
      rightDrive.setVelocity(min_speed, percent);
    } 

    else {
      leftDrive.setVelocity((error + Rotation_correction), percent);
      rightDrive.setVelocity((error - Rotation_correction), percent);
    }
    
    Previous_error = error;

  wait(5, msec);
  }
  leftDrive.stop();
  rightDrive.stop();
}





void Backward_Distance(double Backward_Distance__Distance) {
  leftDrive.setPosition(0.0, degrees);
  rightDrive.setPosition(0.0, degrees);
  inertial_sensor.setRotation(0.0, degrees);


  float error = Backward_Distance__Distance + rotation_forwards.position(degrees);
  float Integral = 0.0f;
  float Previous_error = 0.0f;

  leftDrive.spin(forward);
  rightDrive.spin(forward);

  while ((fabs(leftDrive.position(degrees) + rightDrive.position(degrees))) / 2.0f < Backward_Distance__Distance) {

    error = Backward_Distance__Distance + rotation_forwards.position(degrees);
    Integral = Integral * error;

    float Deriviative = error - Previous_error;
    float Rotation_correction = Kp * error + (Ki * Integral + Kd * Deriviative);

    //upper bound
    if (error > max_speed) {
      leftDrive.setVelocity(-max_speed, percent);
      rightDrive.setVelocity(-max_speed, percent);
    } 
    
    //lower bound
    else if (error < min_speed) {
      leftDrive.setVelocity(-min_speed, percent);
      rightDrive.setVelocity(-min_speed, percent);
    } 
    
    else {
      leftDrive.setVelocity(-(error + Rotation_correction), percent);
      rightDrive.setVelocity(-(error - Rotation_correction), percent);
    }

    Previous_error = error;

  wait(5, msec);
  }

  leftDrive.stop();
  rightDrive.stop();
}
