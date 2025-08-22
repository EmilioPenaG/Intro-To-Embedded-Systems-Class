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
  Init_Serial_UCA1();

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
//------------------------------------------------------------------------
//  IOT STATUS
//------------------------------------------------------------------------
    // IOT OFF
    if(IOT_Timer < 2){
        lcd_4line();
        strcpy(display_line[0], "          ");
        strcpy(display_line[1], "   IOT    ");
        strcpy(display_line[2], "   OFF    ");
        strcpy(display_line[3], "          ");
        display_changed = TRUE;
    }

    // IOT ON
    if (!delay_completed && IOT_Timer >= 2) {
         P3OUT |= IOT_EN;
         delay_completed = 1;
         strcpy(display_line[0], "          ");
         strcpy(display_line[1], "   IOT    ");
         strcpy(display_line[2], "   ON!    ");
         strcpy(display_line[3], "          ");
         display_changed = TRUE;
     }
//------------------------------------------------------------------------
//  IOT START UP
//------------------------------------------------------------------------

   //   Stop saving settings:
   const char StopSaveSet[] = "AT+SYSSTORE=0\r\n";

   //   Update connection settings:
   const char UpdateConnection[] = "AT+CIPMUX=1\r\n";

   //   Configure Server / Port settings:
   const char ConfigurePort[] = "AT+CIPSERVER=1,7373\r\n";

   //   SSID
   const char SSID[] = "AT+CWJAP?\r\n";

   // IP Address
   const char IP[] = "AT+CIFSR\r\n";


   if (IOT_Timer == STOPSAVESET && IOT_State == 0) {
       strcpy(TransmitterA0, StopSaveSet);
       transmitter_readerA0 = 0;
       UCA0IE |= UCTXIE;
       IOT_State = 1; // Move to the next state
   }

   if (IOT_Timer == UPDATECONNECTION && IOT_State == 1) {
       strcpy(TransmitterA0, UpdateConnection);
       transmitter_readerA0 = 0;
       UCA0IE |= UCTXIE;
       IOT_State = 2; // Move to the next state
   }

   if (IOT_Timer == CONFIGPORT && IOT_State == 2) {
       strcpy(TransmitterA0, ConfigurePort);
       transmitter_readerA0 = 0;
       UCA0IE |= UCTXIE;
       IOT_State = 3; // Move to the next state
   }

   if (IOT_Timer == SSIDSET && IOT_State == 3) {
       strcpy(TransmitterA0, SSID);
       transmitter_readerA0 = 0;
       UCA0IE |= UCTXIE;
       IOT_State = 4; // Move to the next state
   }

   if (IOT_Timer == IPADD && IOT_State == 4) {
       strcpy(TransmitterA0, IP);
       transmitter_readerA0 = 0;
       UCA0IE |= UCTXIE;
       IOT_State = 5; // Move to the next state
   }

//--------------------------------------------------------------------------
// DISPLAY SSID and IP ADDRESSS
//--------------------------------------------------------------------------

switch(DISPLAY){

    case BEGINNING:

        break;

    case SSID_display:

// -----------------------------------------------------------------------
        {int ssid_length;
        ssid_length = strlen(SSID_BUFF);
        int start_pos;
        start_pos = (10 - ssid_length) / 2; // Calculate starting position to center SSID

        // Clear display_line[0] and copy SSID_BUFF into the centered position
        memset(display_line[0], ' ', 10);           // Fill with spaces
        strncpy(&display_line[0][start_pos], SSID_BUFF, ssid_length); // Copy SSID centered
        display_line[0][10] = '\0';}
//------------------------------------------------------------------------

        receiver_writeA0 = 0;
        display_changed = TRUE;

        DISPLAY = BEGINNING;

        break;

    case IP_display:
        // Prepare static labels
        strcpy(display_line[1], "IP Address");

        // Place the first 6 characters of the IP in line 2 and the next 6 in line 3
        strncpy(&display_line[2][2], IP_Address_Buf, 7); // Copy the first 6 characters
        display_line[2][10] = '\0';                   // Null-terminate the line

        strncpy(&display_line[3][2], IP_Address_Buf + 7, 6); // Copy the next 6 characters
        display_line[3][10] = '\0';                        // Null-terminate the line

        display_changed = TRUE;

        DISPLAY = BEGINNING;

        break;


    default:break;

}


//-------------------------------------------------------------------------
//  IOT COMMAND SELECT
//-------------------------------------------------------------------------

switch(IOT_select){

    case 'N':

        CHECK();
        STOP();

        break;

    case 'F':

        lcd_BIG_mid();
        strcpy(display_line[0], "          ");
        strcpy(display_line[1], "   RUN    ");
        strcpy(display_line[2], "          ");

        strcpy(TransmitterA1, "RUN\0");
        display_changed = TRUE;

        if (moving_counter < 5) {
            STOP();
        }
        else if (moving_counter >= 5 && moving_counter < 20) {
            CHECK();
            Run_Go_Forward();
        } else {
            IOT_select = 'N';
            moving_counter = 0;
        }

        break;

    case 'B':

        lcd_BIG_mid();
        strcpy(display_line[0], "          ");
        strcpy(display_line[1], "   BACK   ");
        strcpy(display_line[2], "          ");

        strcpy(TransmitterA1, "BACK\0");
        display_changed = TRUE;

        if (moving_counter < 5) {
            STOP();
        }
        else if (moving_counter >= 5 && moving_counter < 20) {
            CHECK();
            Run_Go_Backward();
        } else {
            IOT_select = 'N';  // Reset to 'N' after 2 seconds
            moving_counter = 0;         // Reset counter for the next cycle
        }

        break;

    case 'R':

        lcd_BIG_mid();
        strcpy(display_line[0], "          ");
        strcpy(display_line[1], "   RIGHT   ");
        strcpy(display_line[2], "          ");

        strcpy(TransmitterA1, "RIGHT\0");
        display_changed = TRUE;

        if (moving_counter < 5) {
            STOP();
        }
        else if (moving_counter >= 5 && moving_counter < 20) {
           CHECK();
           Run_Spin_CounterClockwise();
       } else {
           IOT_select = 'N';  // Reset to 'N' after 2 seconds
           moving_counter = 0;         // Reset counter for the next cycle
       }

        break;

    case 'L':

        lcd_BIG_mid();
        strcpy(display_line[0], "          ");
        strcpy(display_line[1], "   LEFT   ");
        strcpy(display_line[2], "          ");

        strcpy(TransmitterA1, "LEFT\0");
        display_changed = TRUE;

        if (moving_counter < 5) {
            STOP();
        }
        else if (moving_counter >= 5 && moving_counter < 20) {
           CHECK();
           Run_Spin_Clockwise();
       } else {
           IOT_select = 'N';  // Reset to 'N' after 2 seconds
           moving_counter = 0;         // Reset counter for the next cycle
       }

        break;

    case 'S':
        lcd_BIG_mid();
        strcpy(display_line[0], "          ");
        strcpy(display_line[1], "   STOP   ");
        strcpy(display_line[2], "          ");

        STOP();

        strcpy(TransmitterA1, "STOP\0");
        display_changed = TRUE;

        IOT_select = 'N';// Reset to 'N' to avoid repeated changes

        break;

    default: break;

}

switch(event){

    case END_EVERYTHING:

        STOP();

        break;

}



  }
//------------------------------------------------------------------------------

}
