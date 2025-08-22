
#include  "msp430.h"
#include  <string.h>
#include  "Include\functions.h"
#include  "Include\LCD.h"
#include  "Include\ports.h"
#include  "Include\macros.h"
#include  "Include\variables.h"


void Detect_Movements(void) {

    switch(state_move){

        case START_STOP: // Initial stop

//            //STOP();  // Initial stop

            state_circle = START_CIRCLE;

                //if(counter > 10){       // Transition to FORWARD state after 2 seconds

                state_move = MOVE_FORWARD;
            //}

            break;

        case MOVE_FORWARD: // Go forward

            if (ADC_Left_Det < 70 && ADC_Right_Det < 70) {

                // Both values are below the forward threshold, so go forward
                STOP();
                Run_Go_Forward_FAST();   // Move forward

                state_move = LOOK_FOR_LINE;
            }

            // IF ALready in Black Line
            else if ((ADC_Left_Det >= STOP_THRESHOLD) && (ADC_Right_Det >= STOP_THRESHOLD)) {

                STOP();  // Stop the car
                STOP_for_2();


                state_move = ALIGN_1;
                        }

             break;


        case LOOK_FOR_LINE: // Look and check if there is a line

            if ((ADC_Left_Det >= STOP_THRESHOLD) || (ADC_Right_Det >= STOP_THRESHOLD)) {

                STOP();  // Stop the car
                STOP_for_5();

                strcpy(display_line[0], "INTERCEPT ");

                display_changed = TRUE;


                state_move = ALIGN_1;
            }

            break;

        case ALIGN_1:   // Do the spin clockwise to align

           if (ADC_Left_Det < FORWARD_THRESHOLD && ADC_Right_Det < FORWARD_THRESHOLD){

               Run_Spin_Clockwise();
               strcpy(display_line[0], " BL Turn  ");

               display_changed = TRUE;

               state_move = ALIGN_2;

           }

           //IF Already in Black Line
           else if ((ADC_Left_Det >= STOP_THRESHOLD) && (ADC_Right_Det >= STOP_THRESHOLD)) {

               Run_Spin_Clockwise();
               state_move = ALIGN_2;

           }

           else {
               state_move = ALIGN_2;
           }

           break;



        case ALIGN_2: // Detect line again and finish Align

            if ((ADC_Left_Det >= CIRCLE_THRESHOLD) && (ADC_Right_Det >= CIRCLE_THRESHOLD)) {

                STOP();  // Stop the car
                STOP_for_2();
                strcpy(display_line[0], " BL Travel  ");
                display_changed = TRUE;
                state_move = FOLLOW_CIRCLE;

           }

            break;

        case FOLLOW_CIRCLE: // Do the circle

            if ((ADC_Left_Det >= STOP_THRESHOLD) || (ADC_Right_Det >= STOP_THRESHOLD)){

                Circle_Machine();

                display_changed = TRUE;

            }

            break;


        default: break;
    }
}







