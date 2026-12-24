#include "main.h"
#include "rw-config.h"

pros::MotorGroup left_motors({-1, -2, 3});
pros::MotorGroup right_motors({4, 5, -6});
pros::Rotation horizontal_sensor(9); //configure sensors with dt
pros::Rotation vertical_sensor(10);
pros::Imu imu(11);

void initialize() { runPreAutonomous(); }
void disabled() {}
void competition_initialize() {}
void autonomous() { runAutonomous(); }
void opcontrol() { runDriver(); }