#include "main.h"

int getLiftPosition(){
   return liftMotors.get_position();
}

void setLiftSpeed(int rpm){
   liftMotors.move_velocity(rpm);
}

// void score(){
//    liftMotors.move_relative(-300, 300);
//    pros::delay(150);
//    openClaw();
//    didJustScore = true;
// }

void goDown(){
   liftMotors.move_absolute(0, 450);
}

void liftOffGround(){
   // if lift height is within ~2 cm of ground, lift 1 cm otherwise do nothing.  getLiftPosition() < 5
   // add a thing to check this whenever intake voltage goes up while intaking?
   if (getLiftPosition() < 200){
      liftMotors.move_relative(200, 300);
   }
}