#include "main.h"

// controller
pros::Controller controller(pros::E_CONTROLLER_MASTER);

// motors and motor groups
// drivetrain
signed char leftFrontPort = -13; //use these variables so i can easily change port im to lazy rn tho
signed char leftLittlePort = -14;
signed char leftBackPort = -15;
pros::Motor leftFrontMotor(leftFrontPort, pros::MotorGearset::blue);
pros::Motor leftLittleMotor(leftLittlePort, pros::MotorGearset::green);
pros::Motor leftBackMotor(leftBackPort, pros::MotorGearset::blue);

signed char rightFrontPort = 18; //use these variables so i can easily change port im to lazy rn tho
signed char rightLittlePort = 17;
signed char rightBackPort = 16;
pros::Motor rightFrontMotor(rightFrontPort, pros::MotorGearset::blue);
pros::Motor rightLittleMotor(rightLittlePort, pros::MotorGearset::green);
pros::Motor rightBackMotor(rightBackPort, pros::MotorGearset::blue);

pros::MotorGroup leftMotors({leftFrontPort, leftLittlePort, leftBackPort}); // left motors - idk if setting gears to blue will work with leftLittleMotor
pros::MotorGroup rightMotors({rightFrontPort, rightLittlePort, rightBackPort}); // right motors - see above
// lift
pros::MotorGroup liftMotors({-1, 9}, pros::MotorGearset::blue, pros::v5::MotorUnits::degrees); // lift motors - up is positive
// toggle motor
pros::Motor toggleMotor(8, pros::MotorGearset::green);
// claw motor
pros::Motor clawMotor(10, pros::MotorGearset::green);

// Pneumatics
pros::adi::Pneumatics pusherPiston('A', false);

// drivetrain settings
lemlib::Drivetrain drivetrain(&leftMotors, // left motor group
                              &rightMotors, // right motor group
                              10, // 10 inch track width - it's 10.25 center to center, but 9.5 in between wheels
                              3.25, // using 3.25" wheels
                              450, // drivetrain rpm is 450
                              8 // horizontal drift 8 with traction wheels. 2 without?
);

// I took a lot out from the original lemlib example project https://github.com/LemLib/LemLib/blob/stable/src/main.cpp

// Inertial Sensor on port 10
pros::Imu imu(10);

// tracking wheels
// horizontal tracking wheel encoder. Rotation sensor, port 20, not reversed
pros::Rotation horizontalEnc(20);
// vertical tracking wheel encoder. Rotation sensor, port 11, reversed
pros::Rotation verticalEnc(-11);
// horizontal tracking wheel. 2.75" diameter, 5.75" offset, back of the robot (negative)
lemlib::TrackingWheel horizontal(&horizontalEnc, lemlib::Omniwheel::NEW_275, -5.75);
// vertical tracking wheel. 2.75" diameter, 2.5" offset, left of the robot (negative)
lemlib::TrackingWheel vertical(&verticalEnc, lemlib::Omniwheel::NEW_275, -2.5);

// lateral motion controller
lemlib::ControllerSettings linearController(10, // proportional gain (kP)
                                            0, // integral gain (kI)
                                            3, // derivative gain (kD)
                                            3, // anti windup
                                            1, // small error range, in inches
                                            100, // small error range timeout, in milliseconds
                                            3, // large error range, in inches
                                            500, // large error range timeout, in milliseconds
                                            20 // maximum acceleration (slew)
);

// angular motion controller
lemlib::ControllerSettings angularController(2, // proportional gain (kP)
                                             0, // integral gain (kI)
                                             10, // derivative gain (kD)
                                             3, // anti windup
                                             1, // small error range, in degrees
                                             100, // small error range timeout, in milliseconds
                                             3, // large error range, in degrees
                                             500, // large error range timeout, in milliseconds
                                             0 // maximum acceleration (slew)
);

// sensors for odometry
lemlib::OdomSensors sensors(&vertical, // vertical tracking wheel
                            nullptr, // vertical tracking wheel 2, set to nullptr as we don't have a second one
                            &horizontal, // horizontal tracking wheel
                            nullptr, // horizontal tracking wheel 2, set to nullptr as we don't have a second one
                            &imu // inertial sensor
);

// input curve for throttle input during driver control
lemlib::ExpoDriveCurve throttleCurve(3, // joystick deadband out of 127
                                     10, // minimum output where drivetrain will move out of 127
                                     1.019 // expo curve gain
);

// input curve for steer input during driver control
lemlib::ExpoDriveCurve steerCurve(3, // joystick deadband out of 127
                                  10, // minimum output where drivetrain will move out of 127
                                  1.019 // expo curve gain
);

// create the chassis
lemlib::Chassis chassis(drivetrain, linearController, angularController, sensors, &throttleCurve, &steerCurve);