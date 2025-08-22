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

        Circle_Timer = 0;

        state_circle = MOVE_FORWARD_CIRCLE;

        break;

    case MOVE_FORWARD_CIRCLE:

        if(ADC_Left_Det >= IF_ON_BLACK && ADC_Right_Det >= IF_ON_BLACK){
                Run_Go_Circle();  // Move forward
        }
            // If the car is veering off the line (based on sensors)
        else if(ADC_Left_Det < IF_ON_BLACK  && ADC_Right_Det >= 105) {
                state_circle = CORRECT_LEFT;  // Correct to the left
            }
        else if(ADC_Right_Det < IF_ON_BLACK && ADC_Left_Det >= 105) {
                state_circle = CORRECT_RIGHT;  // Correct to the right
            }

        if(Circle_Timer >= 150 && Circle_Timer <= 165){
            state_circle = BREAK;
        }

//        if ((ADC_Left_Det >= WHITE_MIN && ADC_Left_Det <= WHITE_MAX) &&
//                (ADC_Right_Det >= WHITE_MIN && ADC_Right_Det <= WHITE_MAX)){
//
//            Run_Go_Backward_SLOW();
//            CHECK();
//        }
//        else{
//
//        if(ADC_Left_Det < IF_ON_BLACK  && ADC_Right_Det >= 105){
//
//            Run_Spin_CounterClockwise();
//            CHECK();
//        }
//        else if(ADC_Left_Det >= BLACK_MIN && ADC_Left_Det <= BLACK_MAX){
//
//            Run_Go_Circle();
//            CHECK();
//        }
//
//        if(ADC_Right_Det < IF_ON_BLACK && ADC_Left_Det >= 105){
//
//            Run_Spin_Clockwise();
//            CHECK();
//        }
//
//        else if(ADC_Right_Det >= BLACK_MIN && ADC_Right_Det <= BLACK_MAX){
//
//            Run_Go_Circle();
//            CHECK();
//
//        }
//        }

            break;

    case CORRECT_RIGHT:

        LEFT_FORWARD_SPEED = VERY_SLOW;  // Keep left wheel moving
        RIGHT_FORWARD_SPEED = WHEEL_OFF;   // Stop right wheel briefly

        CHECK();

           // After a short delay, return to moving forward
        if (ADC_Left_Det >= 96) {
                state_circle = MOVE_FORWARD_CIRCLE;  // Resume forward movement
            }  // Call the function to correct right
        break;

    case CORRECT_LEFT:

        RIGHT_FORWARD_SPEED = VERY_SLOW;  // Keep right wheel moving
        LEFT_FORWARD_SPEED = WHEEL_OFF;      // Stop left wheel briefly

        CHECK();


            // After a short delay, return to moving forward
        if (ADC_Right_Det >= 96) {
                state_circle = MOVE_FORWARD_CIRCLE;  // Resume forward movement
            }   // Call the function to correct left

        break;


    case BREAK:

        strcpy(display_line[0], " BL Circle  ");
        display_changed = TRUE;
        STOP_for_5();

        if(Circle_Timer > 140){
            state_circle = MOVE_FORWARD_CIRCLE;
        }

        break;

    case DANGER:
        STOP();
        event = END_EVERYTHING;
        break;

    default:

        state_circle = MOVE_FORWARD_CIRCLE;

        break;

        }
    }





