#include "main.h"

void setClawSpeed(int speed){
   clawMotor.move_velocity(speed);
}

void closeClaw(){
   setClawSpeed(200);
}

void openClaw(){
   clawMotor.move_relative(-250, 200);
}