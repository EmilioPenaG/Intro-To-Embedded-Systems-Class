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

//===============================================================================
// Main Program
// This is the main routine for the program. Execution of code starts here.
// The operating system is Back Ground Fore Ground.
//===============================================================================

    PM5CTL0 &= ~LOCKLPM5;
// Disable the GPIO power-on default high-impedance mode to activate
// previously configured port settings
  Init_Ports();                        // Initialize Ports
  Init_Clocks();                       // Initialize Clock System
  Init_Conditions();                   // Initialize Variables and Initial Conditions
  Init_LCD();                          // Initialize LCD
  Init_ADC();                          // Initialize ADC
  Init_Timer_B0();                     // Initialize TimerB0
  Init_Timer_B1();                     // Initialize TimerB1
  Init_Timer_B3();                     // Initialize TimerB3
  Init_Serial_UCA0();                  // Initialize UCA 0
  Init_Serial_UCA1();                  // Initialize UCA 1

// Place the contents of what you want on the display, in between the quotes
// Limited to 10 characters per line. EX:
strcpy(display_line[0], "          ");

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
    // Display IOT OFF when IOT is off
    if(IOT_Timer < 2){
        lcd_BIG_mid();
        strcpy(display_line[0], "   IOT    ");
        strcpy(display_line[1], "   OFF    ");
        strcpy(display_line[2], "          ");
        display_changed = TRUE;
    }

    // Display IOT ON when IOT is on
    if (!delay_completed && IOT_Timer >= 2) {
         P3OUT |= IOT_EN;
         delay_completed = 1;
         lcd_BIG_mid();
         strcpy(display_line[0], "   IOT    ");
         strcpy(display_line[1], "   ON!    ");
         strcpy(display_line[2], "          ");
         display_changed = TRUE;
     }

    // Display Waiting for Input
    if (delay_completed == 1 && IOT_Timer >= 8) {
         P3OUT |= IOT_EN;
         delay_completed = 2;
         lcd_4line();
         strcpy(display_line[0], " WAITING  ");
         strcpy(display_line[1], "  INPUT   ");
         strcpy(display_line[2], "          ");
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

// Start sending commands to the IOT for startup whenever device gets powered on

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

   if (IOT_Timer == REST && IOT_State == 5){
       IOT_select = 'E';
       IOT_State = 6;
   }

//--------------------------------------------------------------------------
// DISPLAY SSID and IP ADDRESSS
//--------------------------------------------------------------------------

switch(DISPLAY){

    case BEGINNING:

        break;

    case SSID_display:

        {int ssid_length;
        ssid_length = strlen(SSID_BUFF);
        int start_pos;
        start_pos = (10 - ssid_length) / 2; // Calculate starting position to center SSID

        // Clear display_line[0] and copy SSID_BUFF into the centered position
        memset(display_line[0], ' ', 10);           // Fill with spaces
        strncpy(&display_line[0][start_pos], SSID_BUFF, ssid_length); // Copy SSID centered
        display_line[0][10] = '\0';}

        strcpy(display_line[1], "          ");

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

//-----------------------------------------------------------------------------
// Start seconds counter
//-----------------------------------------------------------------------------

HEXtoBCD(ADC_Left_Det);  // Convert Left Detector ADC value to BCD

HEXtoBCD(ADC_Right_Det); // Convert Right Detector ADC value to BCD

//-----------------------------------------------------------------------------
//  COMMAND SELECT FOR DEVICE
//-----------------------------------------------------------------------------

switch(IOT_select){

    case 'N':   // State = NONE

        CHECK();
        STOP();

        HEXtoBCD(timer_display);     // Convert Thumbwheel ADC value to BCD
        adc_line(4, 5);          // Display on line 4
        display_changed = TRUE;

        state_move = NULL;

        break;

    case 'F':   // State = Forward

        lcd_4line();
        strcpy(display_line[0], "ARRIVED 0X");
        strcpy(display_line[1], "  Emilio  ");
        strcpy(display_line[2], "  Pena    ");
        strcpy(display_line[3], "^F       s");
        HEXtoBCD(timer_display);     // Convert Thumbwheel ADC value to BCD
        adc_line(4, 5);          // Display on line 4


        strcpy(TransmitterA1, "RUN\0");
        display_changed = TRUE;

        if (moving_counter < 2) {
            STOP();
        }
        else if (moving_counter >= 2 && moving_counter < 20) {
            CHECK();
            Run_Go_Forward();
        } else {
            IOT_select = 'N';
            moving_counter = 0;
        }

        break;

    case 'B':   // State = Backwards

        lcd_4line();
        strcpy(display_line[0], "ARRIVED 0X");
        strcpy(display_line[1], "  Emilio  ");
        strcpy(display_line[2], "  Pena    ");
        strcpy(display_line[3], "^B       s");
        HEXtoBCD(timer_display);     // Convert Thumbwheel ADC value to BCD
        adc_line(4, 5);          // Display on line 4

        strcpy(TransmitterA1, "BACK\0");
        display_changed = TRUE;

        if (moving_counter < 2) {
            STOP();
        }
        else if (moving_counter >= 2 && moving_counter < 10) {
            CHECK();
            Run_Go_Backward();
        } else {
            IOT_select = 'N';  // Reset to 'N' after 2 seconds
            moving_counter = 0;         // Reset counter for the next cycle
        }

        break;

    case 'R':   // State = Right

        lcd_4line();
        strcpy(display_line[0], "ARRIVED 0X");
        strcpy(display_line[1], "  Emilio  ");
        strcpy(display_line[2], "  Pena    ");
        strcpy(display_line[3], "^R       s");
        HEXtoBCD(timer_display);     // Convert Thumbwheel ADC value to BCD
        adc_line(4, 5);          // Display on line 4

        strcpy(TransmitterA1, "RIGHT\0");
        display_changed = TRUE;

        if (moving_counter < 2) {
            STOP();
        }
        else if (moving_counter >= 2 && moving_counter < 8) {
           CHECK();
           Run_Spin_CounterClockwise();
       } else {
           IOT_select = 'N';  // Reset to 'N' after 2 seconds
           moving_counter = 0;         // Reset counter for the next cycle
       }

        break;

    case 'L':   // State = Left

        lcd_4line();
        strcpy(display_line[0], "ARRIVED 0X");
        strcpy(display_line[1], "  Emilio  ");
        strcpy(display_line[2], "  Pena    ");
        strcpy(display_line[3], "^L       s");
        HEXtoBCD(timer_display);     // Convert Thumbwheel ADC value to BCD
        adc_line(4, 5);          // Display on line 4

        strcpy(TransmitterA1, "LEFT\0");
        display_changed = TRUE;

        if (moving_counter < 2) {
            STOP();
        }
        else if (moving_counter >= 2 && moving_counter < 5) {
           CHECK();
           Run_Spin_Clockwise();
       } else {
           IOT_select = 'N';  // Reset to 'N' after 2 seconds
           moving_counter = 0;         // Reset counter for the next cycle
       }

        break;

    case 'S':   // State = Stop

        lcd_4line();
        strcpy(display_line[0], "ARRIVED 0X");
        strcpy(display_line[1], "  Emilio  ");
        strcpy(display_line[2], "  Pena    ");
        strcpy(display_line[3], "^S       s");
        HEXtoBCD(timer_display);     // Convert Thumbwheel ADC value to BCD
        adc_line(4, 5);          // Display on line 4

        STOP();

        strcpy(TransmitterA1, "STOP\0");
        display_changed = TRUE;

        IOT_select = 'N';// Reset to 'N' to avoid repeated changes

        break;

    case '^':

        special_function();

        IOT_select = 'N';

        break;

    case 'O':
        strcpy(display_line[0], "  BL Exit ");
        strcpy(display_line[1], "  Emilio  ");
        strcpy(display_line[2], "  Pena    ");
        strcpy(display_line[3], "^O       s");
        HEXtoBCD(timer_display);     // Convert Thumbwheel ADC value to BCD
        adc_line(4, 5);          // Display on line 4
        display_changed = TRUE;

        Leave_Circle();

        break;

    case 'E': // RESET TIMER

        timer_display = NULL;

        break;

    case 'A':

        Autonomous_Machine();
        strcpy(display_line[3], "^A       s");
        HEXtoBCD(timer_display);     // Convert Thumbwheel ADC value to BCD
        adc_line(4, 5);          // Display on line 4
        display_changed = TRUE;


        break;

    case 'C':

        Detect_Movements();
        strcpy(display_line[3], "^C       s");
        HEXtoBCD(timer_display);     // Convert Thumbwheel ADC value to BCD
        adc_line(4, 5);          // Display on line 4
        display_changed = TRUE;

        break;

    case 'X':

        STOP();
        strcpy(display_line[0], " BL Stop   ");
        display_changed = TRUE;
        leave_event = 0;

        break;


    default: break;

}

//--------------------------------------------------------------------------------
// CIRCLE
//---------------------------------------------------------------------------------
switch(event){

    case END_EVERYTHING:

        STOP();
        strcpy(display_line[0], "  DANGER  ");
        strcpy(display_line[1], "  DANGER  ");
        strcpy(display_line[2], "  DANGER  ");
        strcpy(display_line[3], "  DANGER  ");
        display_changed = TRUE;
        STOP();
        P1OUT &= ~RED_LED;

        break;

    default:break;

}

//--------------------------------------------------------------------------------
// TEST PAD COMMAND
//---------------------------------------------------------------------------------

switch(test_pad){

    case 0:


        break;

    case 1:

        lcd_4line();
        strcpy(display_line[0], "ARRIVED 01");

        test_pad = 0;

        break;

    case 2:

        lcd_4line();
        strcpy(display_line[0], "ARRIVED 02");

        test_pad = 0;

        break;

    case 3:

        lcd_4line();
        strcpy(display_line[0], "ARRIVED 03");

        test_pad = 0;

        break;

    case 4:

        lcd_4line();
        strcpy(display_line[0], "ARRIVED 04");
        test_pad = 0;

        break;

    case 5:

        lcd_4line();
        strcpy(display_line[0], "ARRIVED 05");

        test_pad = 0;

        break;

    case 6:

        lcd_4line();
        strcpy(display_line[0], "ARRIVED 06");
        test_pad = 0;

        break;

    case 7:

        lcd_4line();
        strcpy(display_line[0], "ARRIVED 07");

        test_pad = 0;

        break;

    case 8:

        lcd_4line();
        strcpy(display_line[0], "ARRIVED 08");

        test_pad = 0;

        break;

    default:break;


}


  }
//------------------------------------------------------------------------------

}
