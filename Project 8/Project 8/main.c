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
  Init_ADC();
  Init_Timer_B0();
  Init_Timer_B1();
  Init_Timer_B3();
  Init_Serial_UCA0();
//  Init_Serial_UCA1();

// Place the contents of what you want on the display, in between the quotes
// Limited to 10 characters per line
  strcpy(display_line[0], "          ");
  strcpy(display_line[1], "   ECE    ");
  strcpy(display_line[2], "   306    ");
  strcpy(display_line[3], "          ");
  display_changed = TRUE;
//  Display_Update(0,0,0,0);

  wheel_move = 0;
  forward = TRUE;
//------------------------------------------------------------------------------
// Beginning of the "While" Operating System
//------------------------------------------------------------------------------
  while(ALWAYS) {                      // Can the Operating system run
    Pena_StateMachine();            // Run a Time Based State Machine
    Display_Process();                 // Update Display
    P3OUT ^= TEST_PROBE;               // Change State of TEST_PROBE OFF

    if(Last_Time_Sequence != Time_Sequence){
     Last_Time_Sequence = Time_Sequence;
     cycle_time++;
     time_change = 1;
     }


// HEX to BCD --------------------------------------------------------------

    int center_position = (DISPLAY_WIDTH - ADC_VALUE_LENGTH) / 2; // Center position for the values

     HEXtoBCD(ADC_Left_Det);  // Convert Left Detector ADC value to BCD
     //adc_line(1, center_position);          // Display on line 1

     HEXtoBCD(ADC_Right_Det); // Convert Right Detector ADC value to BCD
     //adc_line(2, center_position);          // Display on line 2

     HEXtoBCD(ADC_Thumb);     // Convert Thumbwheel ADC value to BCD
//     adc_line(3, center_position);          // Display on line 3

     // Set the display flag and update the display
     display_changed = TRUE;
     Display_Update(0, 0, 0, 0);

// CHECK

    CHECK();

// When SWITCH PRESSED

    switch (event){

    case TRUE:

        Detect_Movements();

        break;

    case END_EVERYTHING:

        STOP();
        P1OUT &= ~RED_LED;
        break;

    default: break;


    }

// Calibration

    switch (calibration){

    case WHITE_CAL:

        // Make this as close to 85 as possible

        Left_White = ADC_Left_Det;
        Right_White = ADC_Right_Det;

        calibration = NEXT;

        break;

    case NEXT:

        break;

    case BLACK_CAL:

        // Make this the close to 95 as possible

        Left_Black = ADC_Left_Det;
        Right_Black = ADC_Right_Det;

        calibration = NEXT;

        break;

    default: break;


    }


    Process_Buffer_Call();

// Serial Test

    switch (serial){

    case BEGINNING:


        break;

    case RECEIVE:

        //strcpy(ReceiverA0, "");
        update_display = TRUE;


        UCA0BRW = 17;
        UCA1BRW = 17;
        UCA0MCTLW = 0x4A00;
        UCA1MCTLW = 0x4A00;

        Receive_460800();

        break;

    case RECEIVE2:

        strcpy(ReceiverA0, "");
        update_display = TRUE;

         UCA0BRW = 4;
         UCA1BRW = 4;
         UCA0MCTLW = 0x5551;
         UCA1MCTLW = 0x5551;

         Receive_115200();

        break;

    case DISPLAY_RECEIVE:

        strcpy(TransmitterA0, Process_Buffer);
        update_display = TRUE;

        strcpy(display_line[3], TransmitterA0);
        display_changed = TRUE;

        serial = CLEAR;

        break;

    case TRANSMIT:

        UCA0IE |= UCTXIE;

        serial = BEGINNING;


        break;

    case CLEAR:

        memset(ReceiverA0, ' ', sizeof(ReceiverA0));
        memset(Process_Buffer, ' ', sizeof(Process_Buffer));

        break;

    case FINAL:

        //strcpy(TransmitterA0, "         ");
        strcpy(ReceiverA0, "         ");

        update_display = TRUE;
        display_changed = TRUE;

        receiver_writeA0 = BEGINNING;
        transmitter_readerA0 = BEGINNING;

        break;





    default: break;

    }

  }
//------------------------------------------------------------------------------

}
