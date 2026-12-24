#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep

pros::MotorGroup left_motors({-1, -2, 3});
pros::MotorGroup right_motors({4, 5, -6});

lemlib::Drivetrain drivetrain(&left_motors,
                              &right_motors, 
                              10, // trck width
                              lemlib::Omniwheel::NEW_275, //wheel size
                              360, //dt rpm
                              2 //drift
);

pros::Rotation horizontal_sensor(9); //configure sensors with dt
pros::Rotation vertical_sensor(10);
pros::Imu imu(11);
lemlib::TrackingWheel horizontal_tracking_wheel(&horizontal_sensor, lemlib::Omniwheel::NEW_2, -5.75); //do offsets with dt
lemlib::TrackingWheel vertical_tracking_wheel(&vertical_sensor, lemlib::Omniwheel::NEW_2, -2.5);

lemlib::OdomSensors sensors(&vertical_tracking_wheel, 
                            nullptr, 
                            &horizontal_tracking_wheel, 
                            nullptr, 
                            &imu 
);

//pid tuning 

lemlib::ControllerSettings lateral_controller(10, // kP
                                              0, // kI
                                              3, // kD
                                              3, // anti windup
                                              1, // small error range, in inches
                                              100, // small error range timeout, in milliseconds
                                              3, // large error range, in inches
                                              500, // large error range timeout, in milliseconds
                                              20 // slew
);

// angular PID controller
lemlib::ControllerSettings angular_controller(2, // kP
                                              0, // kI
                                              10, // kD
                                              3, // anti windup
                                              1, // small error range, in degrees
                                              100, // small error range timeout, in milliseconds
                                              3, // large error range, in degrees
                                              500, // large error range timeout, in milliseconds
                                              0 // slew
);

lemlib::Chassis chassis(drivetrain, // dt settings
                        lateral_controller, // settings
                        angular_controller, 
                        sensors // odom sens
);

void initialize() {
    left_motors.set_gearing(pros::MotorGears::blue, 0);
    left_motors.set_gearing(pros::MotorGears::blue, 1);
    left_motors.set_gearing(pros::MotorGears::green, 2);

    right_motors.set_gearing(pros::MotorGears::blue, 0);
    right_motors.set_gearing(pros::MotorGears::blue, 1);
    right_motors.set_gearing(pros::MotorGears::green, 2);
	pros::lcd::initialize(); 
    chassis.calibrate();
    while (true) { 
        pros::lcd::print(0, "Vert Sensor: %i", vertical_sensor.get_position());
        pros::lcd::print(1, "Horizon Sensor: %i", horizontal_sensor.get_position());
		//use to find if sensor need to be negative

        pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
        pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
        pros::lcd::print(2, "Theta: %f", chassis.getPose().theta);

        pros::delay(10); //don't remove
    }
}

void disabled() {}

void competition_initialize() {}

void autonomous() {}

void opcontrol() {
	pros::Controller master(pros::E_CONTROLLER_MASTER);
	pros::MotorGroup left_mg({1, -2, 3});    // Creates a motor group with forwards ports 1 & 3 and reversed port 2
	pros::MotorGroup right_mg({-4, 5, -6});  // Creates a motor group with forwards port 5 and reversed ports 4 & 6


	while (true) {
		pros::lcd::print(0, "%d %d %d", (pros::lcd::read_buttons() & LCD_BTN_LEFT) >> 2,
		                 (pros::lcd::read_buttons() & LCD_BTN_CENTER) >> 1,
		                 (pros::lcd::read_buttons() & LCD_BTN_RIGHT) >> 0);  // Prints status of the emulated screen LCDs

		// Arcade control scheme
		int dir = master.get_analog(ANALOG_LEFT_Y);    // Gets amount forward/backward from left joystick
		int turn = master.get_analog(ANALOG_RIGHT_X);  // Gets the turn left/right from right joystick
		left_mg.move(dir - turn);                      // Sets left motor voltage
		right_mg.move(dir + turn);                     // Sets right motor voltage
		pros::delay(20);                               // Run for 20 ms then update
	}
}