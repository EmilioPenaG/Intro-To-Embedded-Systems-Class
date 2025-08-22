#include  "msp430.h"
#include  <string.h>
#include  "Include\functions.h"
#include  "Include\LCD.h"
#include  "Include\ports.h"
#include  "Include\macros.h"
#include  "Include\variables.h"

void Autonomous_Machine(void){

    if (moving_counter < 20) {
        strcpy(display_line[0], " BL Start ");
        STOP();
    }
    else if (moving_counter >= 20 && moving_counter < 72) {
       CHECK();
       Auto_On();
   }
//    else if(moving_counter >= 65 && moving_counter < 95){
//        STOP();
//    }
    else {
       state_move = 0;
       IOT_select = 'C';  // Reset to 'N' after 2 seconds
       moving_counter = 0;         // Reset counter for the next cycle
   }

}

void Leave_Circle(void){

    switch(leave_event){

    case 0:

        if(EXIT_counter < 70){
        strcpy(display_line[0], " BL Stop   ");
        display_changed = TRUE;
        STOP();}

        else {
        counter = 0;
        leave_event = 1;
        }

        break;

    case 1:

        CHECK();
        Run_Spin_Clockwise();  // Start rotating clockwise
        CHECK();

        display_changed = TRUE;

        if (counter >= IN_TIME_SPIN && counter <= OUT_TIME_1) {  // Check if the car has spun long enough
            STOP();  // Stop after the desired rotation
            STOP_for_2();
            leave_event = 2;  // Transition to MOVE_MIDDLE state
            counter = 0;  // Reset the counter for the next state
        }

        break;

    case 2:

        CHECK();
        Run_Go_Forward();  // Move forward to the middle
        CHECK();

        display_changed = TRUE;

        if (counter >= IN_TIME && counter <= OUT_TIME_2) {  // Check if the car has moved far enough
            STOP();  // Stop after reaching the middle
            leave_event = 3;  // Transition to FINISH state
            counter = 0;  // Reset the counter for the next state
        }

        break;

    case 3:

        STOP();
        strcpy(display_line[0], " BL Stop   ");
        display_changed = TRUE;
        IOT_select = 'X';

        break;

    default:break;


    }
}

//strcpy(display_line[0], "ARRIVED 0X");
