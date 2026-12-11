#include "main.h"
#include "pros/adi.hpp"
#include "lemlib/api.hpp" // IWYU pragma: keep

// extern int timer;

extern pros::Controller controller;

extern signed char leftFrontPort;
extern signed char leftLittlePort;
extern signed char leftBackPort;
extern pros::Motor leftFrontMotor;
extern pros::Motor leftLittleMotor;
extern pros::Motor leftBackMotor;

extern signed char rightFrontPort;
extern signed char rightLittlePort;
extern signed char rightBackPort;
extern pros::Motor rightFrontMotor;
extern pros::Motor rightLittleMotor;
extern pros::Motor rightBackMotor;

extern pros::MotorGroup leftMotors;
extern pros::MotorGroup rightMotors;

// lift
extern pros::MotorGroup liftMotors;
extern bool didJustScore;
extern bool didJustLower;
// toggle motor
extern pros::Motor toggleMotor;
// claw motor
extern pros::Motor clawMotor;

// Pneumatics
extern pros::adi::Pneumatics pusherPiston;

// drivetrain settings
extern lemlib::Drivetrain drivetrain;

// Inertial Sensor on port 10
extern pros::Imu imu;

// tracking wheels
// horizontal tracking wheel encoder. Rotation sensor, port 20, not reversed
extern pros::Rotation horizontalEnc;
// vertical tracking wheel encoder. Rotation sensor, port 11, reversed
extern pros::Rotation verticalEnc;
// horizontal tracking wheel. 2.75" diameter, 5.75" offset, back of the robot (negative)
extern lemlib::TrackingWheel horizontal;
// vertical tracking wheel. 2.75" diameter, 2.5" offset, left of the robot (negative)
extern lemlib::TrackingWheel vertical;

// lateral motion controller
extern lemlib::ControllerSettings linearController;

// angular motion controller
extern lemlib::ControllerSettings angularController;

// sensors for odometry
extern lemlib::OdomSensors sensors;

// input curve for throttle input during driver control
extern lemlib::ExpoDriveCurve throttleCurve;

// input curve for steer input during driver control
extern lemlib::ExpoDriveCurve steerCurve;

// create the chassis
extern lemlib::Chassis chassis;