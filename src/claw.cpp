#include "main.h"

void setClawSpeed(int speed){
   clawMotor.move_velocity(speed);
}

void closeClaw(){
   clawMotor.move_relative(500, 200);
}

void openClaw(){
   clawMotor.move_relative(-250, 200);
}