


#include  "msp430.h"
#include  <string.h>
#include  "Include\functions.h"
#include  "Include\LCD.h"
#include  "Include\ports.h"
#include  "Include\macros.h"
#include  "Include\variables.h"


void Detect_Movements(void) {

    switch(state_move){

        case START_STOP:

            STOP();  // Initial stop

            if(counter > 20){       // Transition to FORWARD state after 2 seconds

                state_move = MOVE_FORWARD;
            }

            break;

        case MOVE_FORWARD:

            if (ADC_Left_Det < FORWARD_THRESHOLD && ADC_Right_Det < FORWARD_THRESHOLD) {
                // Both values are below the forward threshold, so go forward
                STOP();
                STOP_for_2();
                Run_Go_Forward();   // Move forward

                state_move = LOOK_FOR_LINE;
            }

             break;


        case LOOK_FOR_LINE:

            if ((ADC_Left_Det >= STOP_THRESHOLD) || (ADC_Right_Det >= STOP_THRESHOLD)) {
                STOP();  // Stop the car
                STOP_for_2();
                strcpy(display_line[0], "LD:       ");
                strcpy(display_line[1], "RD:       ");
                strcpy(display_line[2], "TW:       ");
                strcpy(display_line[3], "LINE:DETCD");
                display_changed = TRUE;

                state_move = ALIGN_1;
            }

            break;

        case ALIGN_1:

           if (ADC_Left_Det < FORWARD_THRESHOLD && ADC_Right_Det < FORWARD_THRESHOLD){

               Run_Spin_Clockwise();
               strcpy(display_line[0], "LD:       ");
               strcpy(display_line[1], "RD:       ");
               strcpy(display_line[2], "TW:       ");
               strcpy(display_line[3], "LINE:DETCD");
               display_changed = TRUE;

               state_move = ALIGN_2;

            break;

           }

        case ALIGN_2:

            if ((ADC_Left_Det >= STOP_THRESHOLD) || (ADC_Right_Det >= STOP_THRESHOLD)) {
                STOP();  // Stop the car
                strcpy(display_line[0], "LD:       ");
                strcpy(display_line[1], "RD:       ");
                strcpy(display_line[2], "TW:       ");
                strcpy(display_line[3], "LINE:DETCD");
                display_changed = TRUE;

           }
            break;



        default: break;
    }
}







