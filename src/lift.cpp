#include "main.h"

int getLiftPosition(){
   return liftMotors.get_position();
}

void setLiftSpeed(int rpm){
   liftMotors.move_velocity(rpm);
}

void liftOffGround(){
   // if lift height is within 2 cm of ground, lift 1 cm otherwise do nothing.  getLiftPosition() < 5
   // add a thing to check this whenever intake voltage goes up while intaking?
   if (getLiftPosition() < 140){
      liftMotors.move_relative(140, 300);
   }
}