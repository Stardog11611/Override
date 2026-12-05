#include "main.h"

void setClawSpeed(int speed){
   clawMotor.move_velocity(speed);
}

void closeClaw(){
   clawMotor.move_velocity(200);
}

void openClaw(){
   clawMotor.move_relative(-90, 200);
}