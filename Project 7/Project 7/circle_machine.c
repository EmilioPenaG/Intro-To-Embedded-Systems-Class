/*
 * circle_machine.c
 */

#include  "Include\functions.h"
#include  "Include\macros.h"
#include  "Include\variables.h"
#include  "msp430.h"

void Circle_Machine(void){

    switch(state_circle){

    case START_CIRCLE:

        STOP();

        timer_display = 0;

        Circle_Timer = 0;

        state_circle = MOVE_FORWARD_CIRCLE;

        break;

    case MOVE_FORWARD_CIRCLE:
            Circle_On();  // Move forward

            // If the car is veering off the line (based on sensors)
            if(ADC_Left_Det < IF_ON_BLACK) {
                state_circle = CORRECT_RIGHT;  // Correct to the left
            }
            else if(ADC_Right_Det < IF_ON_BLACK) {
                state_circle = CORRECT_LEFT;  // Correct to the right
            }

            if(Circle_Timer >= TWO_CIRCLES){
                state_circle = FINISH;  // Stop after completing the circle

            }

            break;

    case CORRECT_RIGHT:

        LEFT_FORWARD_SPEED = VERY_SLOW;  // Keep left wheel moving
        RIGHT_FORWARD_SPEED = WHEEL_OFF;   // Stop right wheel briefly

           // After a short delay, return to moving forward
        if (ADC_Left_Det >= IF_ON_WHITE) {
                state_circle = MOVE_FORWARD_CIRCLE;  // Resume forward movement
            }  // Call the function to correct right
        break;

    case CORRECT_LEFT:

        RIGHT_FORWARD_SPEED = VERY_SLOW;  // Keep right wheel moving
        LEFT_FORWARD_SPEED = WHEEL_OFF;      // Stop left wheel briefly

            // After a short delay, return to moving forward
        if (ADC_Right_Det >= IF_ON_WHITE) {
                state_circle = MOVE_FORWARD_CIRCLE;  // Resume forward movement
            }   // Call the function to correct left

        break;


    case FINISH:

        STOP();
        STOP_for_2(); // Final stop

        strcpy(display_line[2], "   STOP   ");
        display_changed = TRUE;

        state_move = TURN_TO_MIDDLE;

        counter = 0;

        break;

    default:

        state_circle = MOVE_FORWARD_CIRCLE;

        break;

        }
    }





