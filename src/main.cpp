#include "main.h"

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
    chassis.calibrate(); // calibrate sensors

    // the default rate is 50. however, if you need to change the rate, you
    // can do the following.
    // lemlib::bufferedStdout().setRate(...);
    // If you use bluetooth or a wired connection, you will want to have a rate of 10ms

    // for more information on how the formatting for the loggers
    // works, refer to the fmtlib docs

    // thread to for brain screen and position logging
    pros::Task screenTask([&]() {
        while (true) {
            // print robot location to the brain screen
            pros::screen::print(TEXT_MEDIUM, 0, "X: %f", chassis.getPose().x); // x
            pros::screen::print(TEXT_MEDIUM, 1, "Y: %f", chassis.getPose().y); // y
            pros::screen::print(TEXT_MEDIUM, 2, "Theta: %f", chassis.getPose().theta); // heading
            pros::screen::print(TEXT_MEDIUM, 3, "Claw velocity: %f", clawMotor.get_actual_velocity());
            // log position telemetry
            lemlib::telemetrySink()->info("Chassis pose: {}", chassis.getPose());
            // delay to save resources
            pros::delay(50);
        }
    });

    liftMotors.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    toggleMotor.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
}

/**
 * Runs while the robot is disabled
 */
void disabled() {}

/**
 * runs after initialize if the robot is connected to field control
 */
void competition_initialize() {}

// get a path used for pure pursuit
// this needs to be put outside a function
ASSET(example_txt); // '.' replaced with "_" to make c++ happy

/**
 * Runs during auto
 *
 * This is an example autonomous routine which demonstrates a lot of the features LemLib has to offer
 */
void skills(){
    // set position to x:0, y:0, heading:0
    chassis.setPose(0, 0, 0);
    clawMotor.move_voltage(200);
    toggleMotor.tare_position();
    liftMotors.tare_position();
    toggleMotor.move_relative(360*5, 200);
    liftMotors.move_relative(360*1.25, 300);
    while ((toggleMotor.get_position() < 350*5)){
        pros::delay(10);
    }
    // turn to face heading 90 with a very long timeout
    chassis.moveToPoint(0,14,3000,{},false);
    liftMotors.move_absolute(0, 300);
    while ((liftMotors.get_position() > 200)){
        pros::delay(10);
    }
    openClaw();
    // go back after placing
    chassis.moveToPoint(0,3,2000,{.forwards = false}, false);
    //turn horizontally and move that way
    chassis.turnToPoint(18,23,20000,{},false);
    chassis.moveToPoint(18,23,20000,{},false);
    //turn to pin/cup and move to it and try to grab
    chassis.turnToPoint(16,32,20000,{},false);
    chassis.moveToPoint(16,32,20000,{.maxSpeed = 40},false);
    clawMotor.move_relative(360*10, 200);
    //move to the scoring area and move up claw
    liftMotors.move_relative(360*3, 300);
    while ((liftMotors.get_position() < 100)){
        pros::delay(10);
    }
    chassis.moveToPoint(2,20,20000,{},false);
    //score and back up
    liftMotors.move_absolute(0, 300);
    while ((liftMotors.get_position() > 360)){
        pros::delay(10);
    }
    openClaw();
    pros::delay(400);
    //Start of actual difference
    chassis.moveToPoint(27,45,20000,{.forwards = false},false);
    chassis.turnToPoint(37,35,20000,{},false);
    chassis.moveToPoint(37,35,20000,{},false);
    for (int i = 0; i<4; i++){
        chassis.setPose(0,0,0);
        clawMotor.move_relative(360*10, 200);
        pros::delay(1000);
        chassis.moveToPoint(0,-10,20000,{.forwards = false},false);
        liftMotors.move_absolute(360*(3+i), 300);
        chassis.turnToPoint(15,-10,20000,{},false);
        while ((liftMotors.get_position() < 300*(3+i))){
            pros::delay(10);
        }
        chassis.moveToPoint(15,-10,20000,{},false);
        liftMotors.move_absolute(0, 300);
        pros::delay(200);
        openClaw();
        chassis.moveToPoint(0,-10,20000,{.forwards = false},false);
        chassis.turnToPoint(0,0,20000,{},false);
        chassis.moveToPoint(0,0,20000,{},false);
    }
    clawMotor.move_relative(360*10, 200);
    liftMotors.move_absolute(360*(4), 300);
    chassis.turnToPoint(60,-60,20000,{.forwards = false},false);
    chassis.moveToPoint(60,-60,20000,{.forwards=false},false);
    liftMotors.move_absolute(0, 300);
    pros::delay(200);
    openClaw();
}

void autonomous() {
    // set position to x:0, y:0, heading:0
    chassis.setPose(0, 0, 0);
    clawMotor.move_voltage(200);
    toggleMotor.tare_position();
    liftMotors.tare_position();
    toggleMotor.move_relative(360*5, 200);
    liftMotors.move_relative(360*1.25, 300);
    while ((toggleMotor.get_position() < 350*5)){
        pros::delay(10);
    }
    // turn to face heading 90 with a very long timeout
    chassis.moveToPoint(0,14,3000,{},false);
    liftMotors.move_absolute(0, 300);
    while ((liftMotors.get_position() > 200)){
        pros::delay(10);
    }
    openClaw();
    // go back after placing
    chassis.moveToPoint(0,3,2000,{.forwards = false}, false);
    //turn horizontally and move that way
    chassis.turnToPoint(18,23,20000,{},false);
    chassis.moveToPoint(18,23,20000,{},false);
    //turn to pin/cup and move to it and try to grab
    chassis.turnToPoint(16,32,20000,{},false);
    chassis.moveToPoint(16,32,20000,{.maxSpeed = 40},false);
    clawMotor.move_relative(360*10, 200);
    //move to the scoring area and move up claw
    liftMotors.move_relative(360*3, 300);
    while ((liftMotors.get_position() < 100)){
        pros::delay(10);
    }
    chassis.moveToPoint(2,20,20000,{},false);
    //score and back up
    liftMotors.move_absolute(0, 300);
    while ((liftMotors.get_position() > 360)){
        pros::delay(10);
    }
    openClaw();
    pros::delay(400);
    chassis.moveToPoint(10,31,20000,{.forwards = false},false);
    //**OPTIONAL FOR ONLYT SCORING PIN**
    liftMotors.move_absolute(360*1.75, 300);
    // END OF OPTIONAL PART
    //turn to next cup and yoink it
    chassis.turnToPoint(-12,33,20000,{},false);
    chassis.moveToPoint(-12,33,400,{},false);
    chassis.moveToPoint(-12,33,2000,{.maxSpeed = 20},false);
    clawMotor.move_relative(360*20, 200);
    double cmpos = clawMotor.get_position();
    while ((clawMotor.get_position() < cmpos+200)){
        pros::delay(10);
    }
    pros::delay(100);
    liftMotors.move_absolute(360*3, 300);
    while ((liftMotors.get_position() < 100)){
        pros::delay(10);
    }
    //move to 2nd goal and score
    chassis.turnToPoint(-5,48,20000,{.maxSpeed=40},false);
    chassis.moveToPoint(-5,48,1000,{},false);
    liftMotors.move_absolute(0, 300);
    while ((liftMotors.get_position() > 200)){
        pros::delay(10);
    }
    openClaw();
    //move to other toggle and toggle it
    chassis.moveToPoint(-17,43,2000,{.forwards = false},false);
    chassis.moveToPoint(-10,90,2000,{.forwards= false},false);
    toggleMotor.move_relative(360*5, 200);
    // Move to x: 20 and y: 15, and face heading 90. Timeout set to 4000 ms
    // chassis.moveToPose(20, 15, 90, 4000);
    // // Move to x: 0 and y: 0 and face heading 270, going backwards. Timeout set to 4000ms
    // chassis.moveToPose(0, 0, 270, 4000, {.forwards = false});
    // // cancel the movement after it has traveled 10 inches
    // chassis.waitUntil(10);
    // chassis.cancelMotion();
    // // Turn to face the point x:45, y:-45. Timeout set to 1000
    // // dont turn faster than 60 (out of a maximum of 127)
    // chassis.turnToPoint(45, -45, 1000, {.maxSpeed = 60});
    // // Turn to face a direction of 90º. Timeout set to 1000
    // // will always be faster than 100 (out of a maximum of 127)
    // // also force it to turn clockwise, the long way around
    // chassis.turnToHeading(90, 1000, {.direction = AngularDirection::CW_CLOCKWISE, .minSpeed = 100});
    // // Follow the path in path.txt. Lookahead at 15, Timeout set to 4000
    // // following the path with the back of the robot (forwards = false)
    // // see line 116 to see how to define a path
    // chassis.follow(example_txt, 15, 4000, false);
    // // wait until the chassis has traveled 10 inches. Otherwise the code directly after
    // // the movement will run immediately
    // // Unless its another movement, in which case it will wait
    // chassis.waitUntil(10);
    // pros::lcd::print(4, "Traveled 10 inches during pure pursuit!");
    // // wait until the movement is done
    // chassis.waitUntilDone();
    // pros::lcd::print(4, "pure pursuit finished!");
}

/**
 * Runs in driver control
 */
void opcontrol() {
    // controller
    // loop to continuously update motors

    bool pusherPistonExtended = false;

    // used to turn off motors when button isn't held down
    bool isLifting = false; // true if R1/R2 is being pressed
    bool isClosing = false; // true if L1 is pressed
    bool isToggling = false; // true if L2 or Right is pressed

    bool shouldHoldObject = false; // true if claw grasped an object; if true, claw spins slowly inwards
    bool hasLiftedOffGround = false; // used to lift claw off ground when grabbing object
    int timeSlowed = 0; // to detect if claw is going slowly (because it's grabbing an object)
    int time = 0; // time that program has been running, in ms
    int timeOfLastLower = 0; // time that lift was last lowered
    int timeOfLastScore = 0; // time that claw was last opened after lift was lowered

    while (true) {
        time += 10;
        // get joystick positions
        int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
        // move the chassis with curvature drive
        chassis.arcade(leftY, rightX);

        if (time > timeOfLastScore + 1000){
            didJustScore = false;
        }
        if(time > timeOfLastLower + 1000){
            didJustLower = false;
        }
        if (leftY < -20 && didJustScore){
            didJustScore = false;
            pros::delay(100);
            goDown();
        }

        // TOGGLE CONTROLS        
        if (controller.get_digital(DIGITAL_L2)){
            setToggleSpeed(200);
            isToggling = true;
        }
        else if (controller.get_digital(DIGITAL_RIGHT)){
            setToggleSpeed(-50);
            isToggling = true;
        }
        else if (isToggling){
            setToggleSpeed(0);
            isToggling = false;
        }

        // LIFT CONTROLS
        if (controller.get_digital(DIGITAL_R1)){
            setLiftSpeed(600);
            if (shouldHoldObject && !isLifting){
                shouldHoldObject = false;
                hasLiftedOffGround = false;
            }
            isLifting = true;
        }
        else if(controller.get_digital(DIGITAL_R2)){
            setLiftSpeed(-450);
            isLifting = true;
            didJustLower = true;
            timeOfLastLower = time;
        }
        else if (isLifting){
            setLiftSpeed(0);
            isLifting = false;
        }
        if(controller.get_digital(DIGITAL_B)){
            goDown();
        }

        // CLAW CONTROLS
        if(controller.get_digital(DIGITAL_L1)){
            setClawSpeed(200);
            isClosing = true;
        }
        else if (shouldHoldObject){
            setClawSpeed(10);
            if (clawMotor.get_actual_velocity() == 0){
                shouldHoldObject = false;
                setClawSpeed(0);
            }
        }
        else if (isClosing){
            setClawSpeed(0);
            isClosing = false;
        }
        if(controller.get_digital(DIGITAL_DOWN)){
            if(shouldHoldObject){
                setClawSpeed(0);
            }
            shouldHoldObject = false;
            hasLiftedOffGround = false;
            isClosing = false;
            openClaw();
            if (didJustLower){
                didJustScore = true;
                timeOfLastScore = time;
            }
        }
        if(isClosing && clawMotor.get_actual_velocity() <= 30){
            if (timeSlowed > 80){
                shouldHoldObject = true;
                if (!hasLiftedOffGround){
                    liftOffGround();
                    hasLiftedOffGround = true;
                }
            }
            else {
                timeSlowed += 10;
            }
        }
        else {
            timeSlowed = 0;
        }

        // PUSHER CONTROLS
        if(controller.get_digital(DIGITAL_Y)){
            if(pusherPistonExtended){
                pusherPiston.retract();
                pusherPistonExtended = false;
                pros::delay(200);
            }
            else{
                pusherPiston.extend();
                pusherPistonExtended = true;
                pros::delay(200);
            }
        }

        // delay to save resources
        pros::delay(10);
    }
}