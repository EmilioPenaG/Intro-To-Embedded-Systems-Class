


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

            STOP();  // Initial stop

                if(counter > 20){       // Transition to FORWARD state after 2 seconds

                state_move = MOVE_FORWARD;
            }

            break;

        case MOVE_FORWARD: // Go forward

            if (ADC_Left_Det < FORWARD_THRESHOLD && ADC_Right_Det < FORWARD_THRESHOLD) {

                // Both values are below the forward threshold, so go forward
                STOP();
                STOP_for_2();
                Run_Go_Forward();   // Move forward

                state_move = LOOK_FOR_LINE;
            }

            // IF ALready in Black Line
            else if ((ADC_Left_Det >= STOP_THRESHOLD) || (ADC_Right_Det >= STOP_THRESHOLD)) {

                STOP();  // Stop the car
                STOP_for_2();

                strcpy(display_line[2], "LINE:DETCD");
                display_changed = TRUE;

                state_move = ALIGN_1;
                        }

             break;


        case LOOK_FOR_LINE: // Look and check if there is a line

            if ((ADC_Left_Det >= STOP_THRESHOLD) || (ADC_Right_Det >= STOP_THRESHOLD)) {

                STOP();  // Stop the car
                STOP_for_2();

                strcpy(display_line[2], "LINE:DETCD");
                display_changed = TRUE;


                state_move = ALIGN_1;
            }

            break;

        case ALIGN_1:   // Do the spin clockwise to align

           if (ADC_Left_Det < FORWARD_THRESHOLD && ADC_Right_Det < FORWARD_THRESHOLD){

               Run_Spin_Clockwise();

               state_move = ALIGN_2;

           }

           //IF Already in Black Line
           else if ((ADC_Left_Det >= STOP_THRESHOLD) || (ADC_Right_Det >= STOP_THRESHOLD)) {

               state_move = ALIGN_2;

           }

           break;



        case ALIGN_2: // Detect line again and finsih Align

            if ((ADC_Left_Det >= CIRCLE_THRESHOLD) && (ADC_Right_Det >= CIRCLE_THRESHOLD)) {

                STOP();  // Stop the car
                STOP_for_2();

                state_move = FOLLOW_CIRCLE;


           }

            break;

        case FOLLOW_CIRCLE: // Do the circle

            if ((ADC_Left_Det >= STOP_THRESHOLD) || (ADC_Right_Det >= STOP_THRESHOLD)){

                Circle_Machine();

                strcpy(display_line[2], "  CIRCLE  ");
                HEXtoBCD(timer_display);     // Convert Thumbwheel ADC value to BCD
                adc_line(4, 2);          // Display on line 3
                display_changed = TRUE;

            }

            break;

        case TURN_TO_MIDDLE:

            CHECK();
            Run_Spin_Clockwise();  // Start rotating clockwise
            CHECK();

            strcpy(display_line[2], "  ALIGN   ");
            display_changed = TRUE;

            if (counter >= IN_TIME_SPIN && counter <= OUT_TIME) {  // Check if the car has spun long enough
                STOP();  // Stop after the desired rotation
                STOP_for_2();
                state_move = MOVE_MIDDLE;  // Transition to MOVE_MIDDLE state
                counter = 0;  // Reset the counter for the next state
            }

            break;

        case MOVE_MIDDLE:

            CHECK();
            Run_Go_Forward();  // Move forward to the middle
            CHECK();

            strcpy(display_line[2], "  MIDDLE  ");
            display_changed = TRUE;

            if (counter >= IN_TIME && counter <= OUT_TIME) {  // Check if the car has moved far enough
                STOP();  // Stop after reaching the middle
                state_move = END_7;  // Transition to FINISH state
                counter = 0;  // Reset the counter for the next state
            }

            break;

        case END_7:

            STOP();

            break;

        default: break;
    }
}







