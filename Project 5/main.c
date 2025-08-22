//------------------------------------------------------------------------------
//
//  Description: This file contains the Main Routine - "While" Operating System
//
//  Emilio Pena
//  Sept 2024
//  Built with Code Composer Version: CCS12.4.0.00007_win64
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
#include  "msp430.h"
#include  <string.h>
#include  "Include\functions.h"
#include  "Include\LCD.h"
#include  "Include\ports.h"
#include  "Include\macros.h"
#include  "Include\variables.h"
#include  "Include\state_machine.h"
#include  "Include\movements.h"



void main(void){
//    WDTCTL = WDTPW | WDTHOLD;   // stop watchdog timer

//------------------------------------------------------------------------------
// Main Program
// This is the main routine for the program. Execution of code starts here.
// The operating system is Back Ground Fore Ground.
//------------------------------------------------------------------------------

    PM5CTL0 &= ~LOCKLPM5;
// Disable the GPIO power-on default high-impedance mode to activate
// previously configured port settings
  Init_Ports();                        // Initialize Ports
  Init_Clocks();                       // Initialize Clock System
  Init_Conditions();                   // Initialize Variables and Initial Conditions
  Init_LCD();                          // Initialize LCD
  Init_Timer_B0();

// Place the contents of what you want on the display, in between the quotes
// Limited to 10 characters per line
  strcpy(display_line[0], "   NCSU   ");
  strcpy(display_line[1], " WOLFPACK ");
  strcpy(display_line[2], "  ECE306  ");
  strcpy(display_line[3], "  GP I/O  ");
  display_changed = TRUE;
//  Display_Update(0,0,0,0);

  wheel_move = 0;
  forward = TRUE;
//------------------------------------------------------------------------------
// Beginning of the "While" Operating System
//------------------------------------------------------------------------------
  while(ALWAYS) {                      // Can the Operating system run
    Pena_StateMachine();            // Run a Time Based State Machine
    Switches_Process();           // Check for switch state change
    Display_Process();                 // Update Display
    P3OUT ^= TEST_PROBE;               // Change State of TEST_PROBE OFF

    if(Last_Time_Sequence != Time_Sequence){
     Last_Time_Sequence = Time_Sequence;
     cycle_time++;
     time_change = 1;
     }
// CHECK

    CHECK();

// SWTICH EVENT --------------------------------------------------------------

    switch(event){

     case 100:
         STOP();
         strcpy(display_line[0], "          ");
         strcpy(display_line[1], "   MODE:  ");
         strcpy(display_line[2], "  FORWARD ");
         strcpy(display_line[3], "          ");
         display_changed = TRUE;
         Run_Go_Forward();
         break;// +10

     case 110:
         STOP();
         strcpy(display_line[0], "          ");
         strcpy(display_line[1], "   MODE:  ");
         strcpy(display_line[2], "   PAUSE  ");
         strcpy(display_line[3], "          ");
         display_changed = TRUE;
         break; // +10

     case 120:
         STOP();
         strcpy(display_line[0], "          ");
         strcpy(display_line[1], "   MODE:  ");
         strcpy(display_line[2], " BACKWARD ");
         strcpy(display_line[3], "          ");
         display_changed = TRUE;
         Run_Go_Backward();
         break; // +20

     case 140:
         STOP();
         strcpy(display_line[0], "          ");
         strcpy(display_line[1], "   MODE:  ");
         strcpy(display_line[2], "   PAUSE  ");
         strcpy(display_line[3], "          ");
         display_changed = TRUE;
         break;// +10

     case 150:
         STOP();
         strcpy(display_line[0], "          ");
         strcpy(display_line[1], "   MODE:  ");
         strcpy(display_line[2], "  FORWARD ");
         strcpy(display_line[3], "          ");
         display_changed = TRUE;
         Run_Go_Forward();
         break; // +10

     case 160:
         STOP();
         strcpy(display_line[0], "          ");
         strcpy(display_line[1], "   MODE:  ");
         strcpy(display_line[2], "   PAUSE  ");
         strcpy(display_line[3], "          ");
         display_changed = TRUE;
         break; // +10

     case 170:
         STOP();
         strcpy(display_line[0], "          ");
         strcpy(display_line[1], "   MODE:  ");
         strcpy(display_line[2], " CLCKWISE ");
         strcpy(display_line[3], "          ");
         display_changed = TRUE;
         Run_Spin_Clockwise();
         break; // +30

     case 200:
         STOP();
         strcpy(display_line[0], "          ");
         strcpy(display_line[1], "   MODE:  ");
         strcpy(display_line[2], "   PAUSE  ");
         strcpy(display_line[3], "          ");
         display_changed = TRUE;
         break; // +20

     case 220:
         STOP();
         strcpy(display_line[0], "          ");
         strcpy(display_line[1], "   MODE:  ");
         strcpy(display_line[2], " COUNTCLCK");
         strcpy(display_line[3], "          ");
         display_changed = TRUE;
         Run_Spin_CounterClockwise();
         break; // +30

     case 250:
         STOP();
         strcpy(display_line[0], "          ");
         strcpy(display_line[1], "   MODE:  ");
         strcpy(display_line[2], " FINISHED ");
         strcpy(display_line[3], "          ");
         display_changed = TRUE;
         break; // +20

     default:
         break;

     }

// CHECK

    CHECK();

  }
//------------------------------------------------------------------------------

}
