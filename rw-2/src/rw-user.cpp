#include "rw-config.h"

// Modify autonomous, driver, or pre-auton code below. src/main.cpp calls these.

void runAutonomous() {
  runSelectedAuton();
}

// Controller sticks read -127 to 127; RW's driver functions take -100 to 100
double stick(pros::controller_analog_e_t axis) {
  return controller_1.get_analog(axis) * 100.0 / 127.0;
}

void runDriver() {
  stopChassis(pros::MotorBrake::coast);
  heading_correction = false;
  while (true) {
    // default arcade drive or replace it with your preferred driver code here:
    driverTank(stick(pros::E_CONTROLLER_ANALOG_LEFT_Y), stick(pros::E_CONTROLLER_ANALOG_LEFT_X));
    pros::delay(10);
  }
}

void dtsettings() {
  left_chassis.set_gearing(pros::MotorGears::blue, 0);
  left_chassis.set_gearing(pros::MotorGears::blue, 1);
  left_chassis.set_gearing(pros::MotorGears::green, 2);

  right_chassis.set_gearing(pros::MotorGears::blue, 0);
  right_chassis.set_gearing(pros::MotorGears::blue, 1);
  right_chassis.set_gearing(pros::MotorGears::green, 2);

  left_chassis.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
  right_chassis.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
  left_chassis.tare_position();
  right_chassis.tare_position();
}

void runPreAutonomous() {
  inertial_sensor.reset(true);
  startOdometry();
  dtsettings();

  // Autonomous routines for the selector, in the order they appear on the Brain screen
  addAuton("Tuning Test", exampleAuton);
  addAuton("Odom Test", exampleAuton2);
  addAuton("Async Example", asyncExample);
  addAuton("Path Example", pathExample);
  addAuton("Profiled Example", profiledExample);
  addAuton("Drive Calibration", calibrateDrive);  // For the simulator (see the docs: Simulator > Calibrating)
  startAutonSelector();
}
