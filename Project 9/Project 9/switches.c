
//------------------------------------------------------------------------------
//
//  Description: This file contains the Switches
//
//  Emilio Pena
//  Sept 2024
//  Built with IAR Embedded Workbench Version: V7.3.1.3987 (6.40.1)
//------------------------------------------------------------------------------
#include  "msp430.h"
#include  <string.h>
#include  "Include\functions.h"
#include  "Include\LCD.h"
#include  "Include\ports.h"
#include  "Include\macros.h"
#include  "Include\variables.h"


#pragma vector=PORT4_VECTOR
__interrupt void switch1_interrupt(void) {
// Switch 1 - Configuration ================================================================================================
    if (P4IFG & SW1) {

        SW1_counter_for_debounce = 0;
        P4IE &= ~SW1;       // 1. Disable Switch 1
        P4IFG &= ~SW1;       // 2. Clear Switch 1 Flag
        TB0CCTL1 |= CCIE;    // 5. Enable TimerB0_1

//==========================================================================================================================

// START SW1 ------------------------------------------------------------------

        menu_switch++;


        if (menu_switch == 1){

            test = 1;


        }

        if (menu_switch == 2){

            test = 2;

        }

        if (menu_switch > 2){

            menu_switch = 0;
        }
// END SW1 ---------------------------------------------------------------------
    }
//------------------------------------------------------------------------------
}
//------------------------------------------------------------------------------
// Port 2 interrupt for switch 2, it is disabled for the duration
// of the debounce time. Debounce time is set for 1 second
#pragma vector=PORT2_VECTOR
__interrupt void switch2_interrupt(void) {
// Switch 2 - Configuration ====================================================================================================
    if (P2IFG & SW2) {

        SW2_counter_for_debounce = 0;
        P2IE &= ~SW2;       // 1. Disable Switch 2
        P2IFG &= ~SW2;       // 2. Clear Switch 2 Flag
        TB0CCTL2 |= CCIE;     // 5. Enable TimerB0_2

//==============================================================================================================================

// START SW2 -------------------------------------------------------------------



        if(menu_switch == 1){




        }

        if(menu_switch == 2){




        }
// END SW2 ---------------------------------------------------------------------
    }
//------------------------------------------------------------------------------
}



