//------------------------------------------------------------------------------
// Serial Communication Timers
//-----------------------------------------------------------------------------

#include  "msp430.h"
#include  "Include\macros.h"
#include  "Include\variables.h"
#include  "Include\ports.h"
#include  <stddef.h>
#include <string.h>


void Init_Serial_UCA0(void){
//------------------------------------------------------------------------------
// TX error (%) RX error (%)
// BRCLK Baudrate UCOS16 UCBRx UCFx UCSx neg pos neg pos
// 8000000 4800 1 104 2 0xD6 -0.08 0.04 -0.10 0.14
// 8000000 9600 1 52 1 0x49 -0.08 0.04 -0.10 0.14
// 8000000 19200 1 26 0 0xB6 -0.08 0.16 -0.28 0.20
// 8000000 57600 1 8 10 0xF7 -0.32 0.32 -1.00 0.36
// 8000000 115200 1 4 5 0x55 -0.80 0.64 -1.12 1.76
// 8000000 460800 0 17 0 0x4A -2.72 2.56 -3.76 7.28
//------------------------------------------------------------------------------
// Configure eUSCI_A0 for UART mode
 UCA0CTLW0 = 0;
 UCA0CTLW0 |= UCSWRST ; // Put eUSCI in reset
 UCA0CTLW0 |= UCSSEL__SMCLK; // Set SMCLK as fBRCLK
 UCA0CTLW0 &= ~UCMSB; // MSB, LSB select
 UCA0CTLW0 &= ~UCSPB; // UCSPB = 0(1 stop bit) OR 1(2 stop bits)
 UCA0CTLW0 &= ~UCPEN; // No Parity
 UCA0CTLW0 &= ~UCSYNC;
 UCA0CTLW0 &= ~UC7BIT;
 UCA0CTLW0 |= UCMODE_0;
// BRCLK Baudrate UCOS16 UCBRx UCFx UCSx neg pos neg pos
// 8000000 115200 1 4 5 0x55 -0.80 0.64 -1.12 1.76
// UCA?MCTLW = UCSx + UCFx + UCOS16
 UCA0BRW = 4;               // Set baud rate to 460,800
 UCA0MCTLW = 0x551;         // Set modulation pattern for 460,800
 UCA0CTLW0 &= ~UCSWRST ; // release from reset
 //UCA0TXBUF = 0x00; // Prime the Pump
 UCA0IE |= UCRXIE; // Enable RX interrupt
//------------------------------------------------------------------------------
}

void Init_Serial_UCA1(void){
//------------------------------------------------------------------------------
// TX error (%) RX error (%)
// BRCLK Baudrate UCOS16 UCBRx UCFx UCSx neg pos neg pos
// 8000000 4800 1 104 2 0xD6 -0.08 0.04 -0.10 0.14
// 8000000 9600 1 52 1 0x49 -0.08 0.04 -0.10 0.14
// 8000000 19200 1 26 0 0xB6 -0.08 0.16 -0.28 0.20
// 8000000 57600 1 8 10 0xF7 -0.32 0.32 -1.00 0.36
// 8000000 115200 1 4 5 0x55 -0.80 0.64 -1.12 1.76
// 8000000 460800 0 17 0 0x4A -2.72 2.56 -3.76 7.28
//------------------------------------------------------------------------------
// Configure eUSCI_A1 for UART mode
 UCA1CTLW0 = 0;
 UCA1CTLW0 |= UCSWRST ; // Put eUSCI in reset
 UCA1CTLW0 |= UCSSEL__SMCLK; // Set SMCLK as fBRCLK
 UCA1CTLW0 &= ~UCMSB; // MSB, LSB select
 UCA1CTLW0 &= ~UCSPB; // UCSPB = 0(1 stop bit) OR 1(2 stop bits)
 UCA1CTLW0 &= ~UCPEN; // No Parity
 UCA1CTLW0 &= ~UCSYNC;
 UCA1CTLW0 &= ~UC7BIT;
 UCA1CTLW0 |= UCMODE_0;
// BRCLK Baudrate UCOS16 UCBRx UCFx UCSx neg pos neg pos
// 8000000 115200 1 4 5 0x55 -0.80 0.64 -1.12 1.76
// UCA?MCTLW = UCSx + UCFx + UCOS16

 UCA1BRW = 4;               // Set baud rate to 460,800
 UCA1MCTLW = 0x5551;         // Set modulation pattern for 460,800

 PC_Comm_EN = 0;

 UCA1CTLW0 &= ~UCSWRST ; // release from reset
 //UCA1TXBUF = 0x00; // Prime the Pump
 UCA1IE |= UCRXIE; // Enable RX interrupt
//------------------------------------------------------------------------------
}


// ISR for 0 and 1

#pragma vector = EUSCI_A0_VECTOR
__interrupt void eUSCI_A0_ISR(void){ //This interrupt is the interrupt relating to serial communication port UCA0
//------------------------------------------------------------------------------
// Interrupt name: eUSCI_A0_ISR
// Description: This interrupt transmits and receives through UCA0
//====================================================================================
//  IOT
//=====================================================================================
//  UCA 0 Receiver // Receive from IOT
//====================================================================================

    switch(__even_in_range(UCA0IV,0x08)){

        case 0: break; //Vector 0 - no interrupt

        case 2: // IOT ReceiverA0 - Rx1IFG
            receiver_valueA0 = UCA0RXBUF;

//=======================================================================================
//  Command ^
//=======================================================================================
            if (receiver_valueA0 == '^') {

                command_mode = 1;
                ignore_input_after_special = 1;

            }

            else if (command_mode == 1) {

                // Process command mode inputs

                if (receiver_valueA0 == 'F') {

                    moving_counter = 0;
                    IOT_select = 'F';
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == 'B') {

                    moving_counter = 0;
                    IOT_select = 'B';
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == 'R') {

                    moving_counter = 0;
                    IOT_select = 'R';
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == 'L') {

                    moving_counter = 0;
                    IOT_select = 'L';
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == 'S') {

                    IOT_select = 'S';
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == '1') {

                    test_pad = 1;
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == '2') {

                    test_pad = 2;
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == '3') {

                    test_pad = 3;
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == '4') {

                    test_pad = 4;
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == '5') {

                    test_pad = 5;
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == '6') {

                    test_pad = 6;
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == '7') {

                    test_pad = 7;
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == '8') {

                    test_pad = 8;
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == 'C') {

                    moving_counter = 0;
                    IOT_select = 'C';
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == 'E') {

                    moving_counter = 0;
                    IOT_select = 'E';
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == 'O') {

                    moving_counter = 0;
                    EXIT_counter = 0;
                    IOT_select = 'O';
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA0 == 'A') {

                    moving_counter = 0;
                    IOT_select = 'A';
                    ignore_input_after_special = 1;

                }

                else {IOT_select = '^';}

                command_mode = 0;

            }

//==========================================================================================
// Echo/Termite Commands
//==========================================================================================

             if(!ignore_input_after_special) {

                ReceiverA0[receiver_writeA0++] = receiver_valueA0;

                if (receiver_writeA0 >= sizeof(ReceiverA0)) {
                    receiver_writeA0 = BEGINNING;
                }

//===========================================================================================
//  SSID and IP
//===========================================================================================

                // Check if "P:" is detected to start capturing the SSID
                if (!capture_ssid && !capture_in_progress && ReceiverA0[receiver_writeA0 - 2] == 'P' && receiver_valueA0 == ':') {
                    ssid_flag = 1;
                }

                // Start capturing SSID after detecting `ssid_flag` and opening quote `"`
                else if (ssid_flag && receiver_valueA0 == '"') {
                    capture_ssid = 1;
                    capture_in_progress = 1;
                    ssid_index = 0;
                    ssid_flag = 0; // Reset ssid_flag as we now enter capture mode

                }

                // Capture SSID characters until the closing `"` or max 10 chars
                else if (capture_ssid && receiver_valueA0 != '"') {
                    SSID_BUFF[ssid_index++] = receiver_valueA0;
                    if (ssid_index >= 10) {
                        SSID_BUFF[ssid_index] = '\0';  // Null-terminate SSID if max length reached
                        capture_ssid = 0;              // Stop capturing
                        capture_in_progress = 0;
                        DISPLAY = SSID_display;        // Set display update flag
                    }
                }

                // End SSID capture when closing quote `"` is detected
                else if (capture_ssid && receiver_valueA0 == '"') {
                    SSID_BUFF[ssid_index] = '\0';  // Null-terminate SSID
                    capture_ssid = 0;               // Stop capturing
                    capture_in_progress = 0;
                    DISPLAY = SSID_display;         // Set display update flag

                }


//----------------------------------------------------------------------------------


                if (!capture_ip && !capture_in_progress && ReceiverA0[receiver_writeA0 - 2] == 'P' && receiver_valueA0 == ',') {
                                    ip_flag = 1;
                                    capture_ip = 1;
                                    ip_index = 0;
                                }

                else if (ip_flag && receiver_valueA0 == '"') {
                    capture_ip = 1;
                    capture_in_progress = 1;
                    ip_index = 0;
                    ip_flag = 0; // Reset ssid_flag as we now enter capture mode

                }

                // Begin capturing IP address after the opening quote
                else if (capture_ip && receiver_valueA0 != '"') {
                    IP_Address_Buf[ip_index++] = receiver_valueA0;
                    if (ip_index >= sizeof(IP_Address_Buf) - 1) {  // Limit buffer size
                        capture_ip = 0;
                        DISPLAY = IP_display;
                    }
                }

                // Finish IP capture on the second quote
                else if (capture_ip && receiver_valueA0 == '"') {
                    IP_Address_Buf[ip_index] = '\0';  // Null-terminate IP string
                    capture_ip = 0;
                    DISPLAY = IP_display;
                }

//========================================================================================


                TransmitterA1[transmitter_readerA1] = receiver_valueA0;

                UCA1IE |= UCTXIE;

           }

            if (receiver_valueA0 == '\n' || receiver_valueA0 == '\r') {
                    ignore_input_after_special = 0;
                    command_mode = 0;
            }



        break;

//==========================================================================================

        case 4: // IOT TransmitterA0 - TX1IFG

//==========================================================================================
//  UCA 0 Transmitter // Transmit To IOT
//==========================================================================================

            UCA0TXBUF = TransmitterA0[transmitter_readerA0]; // Send main character
            TransmitterA0[transmitter_readerA0++] = NULL;

            if (transmitter_readerA0 >= sizeof(TransmitterA0)) {
                transmitter_readerA0 = BEGINNING;
            }
            if (TransmitterA0[transmitter_readerA0] == NULL) {
                UCA0IE &= ~UCTXIE; // Disable interrupt if buffer is empty and no CR to send
                transmitter_readerA0 = BEGINNING;
            }


                break;
        default:
            break;
    }
}

//==========================================================================================


#pragma vector = EUSCI_A1_VECTOR
__interrupt void eUSCI_A1_ISR(void){ //This interrupt is the interrupt relating to serial communication port UCA1
//------------------------------------------------------------------------------
// Interrupt name: eUSCI_A1_ISR
// Description: This interrupt transmits and receives through UCA1
//=============================================================================
//  USB
//=============================================================================
//  UCA 1 Receiver // Receive from Terminal
//=============================================================================
    switch(__even_in_range(UCA1IV,0x08)){

        case 0: break; //Vector 0 - no interrupt

        case 2: // USB ReceiverA1 - Rx1IFG
            receiver_valueA1 = UCA1RXBUF;

//==========================================================================================
// Command ^
//===========================================================================================

            // Check for ^ character
            if (receiver_valueA1 == '^') {

                command_mode = 1;
                ignore_input_after_special = 1;

            }

            else if (command_mode == 1) {
                // Process command mode inputs

                if (receiver_valueA1 == 'F') {

                    moving_counter = 0;
                    IOT_select = 'F';
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA1 == 'B') {

                    moving_counter = 0;
                    IOT_select = 'B';
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA1 == 'R') {

                    moving_counter = 0;
                    IOT_select = 'R';
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA1 == 'L') {

                    moving_counter = 0;
                    IOT_select = 'L';
                    ignore_input_after_special = 1;

                }

                else if (receiver_valueA1 == 'S') {

                    IOT_select = 'S';
                    ignore_input_after_special = 1;

                }

                else {IOT_select = '^';}

                command_mode = 0;

            }

//==========================================================================================
//  If No Special Sign : ECHO IOT Command
//==========================================================================================

             if(!ignore_input_after_special) {

                ReceiverA1[receiver_writeA1++] = receiver_valueA1;

                if (receiver_writeA1 >= sizeof(ReceiverA1)) {
                    receiver_writeA1 = BEGINNING;
                }

                if (!PC_Comm_EN) { // Enable transmission if this is the first character
                    PC_Comm_EN = 1;
                }

                TransmitterA0[transmitter_readerA0] = receiver_valueA1;

                UCA0IE |= UCTXIE;

           }

            if (receiver_valueA1 == '\n' || receiver_valueA1 == '\r') {
                    ignore_input_after_special = 0;
                    command_mode = 0;
            }

        break;

//==========================================================================================

        case 4: // USB TransmitterA1 - TX1IFG

//==========================================================================================
//  UCA 1 Transmitter // To Termite / To Check Info
//==========================================================================================

            UCA1TXBUF = TransmitterA1[transmitter_readerA1];
            TransmitterA1[transmitter_readerA1++] = NULL;

            if(transmitter_readerA1 >= sizeof(TransmitterA1)){
                transmitter_readerA1 = BEGINNING;
            }
            if (TransmitterA1[transmitter_readerA1] == NULL) {
                UCA1IE &= ~UCTXIE;
                transmitter_readerA1 = BEGINNING;
            }
                break;
        default:
            break;
    }
}
 //------------------------------------------------------------------------------

// Project 9

void special_function(void) {

    const char response[] = "Command ^\r\n";

    strcpy(TransmitterA1, response);
    transmitter_readerA1 = 0; // Reset the transmitter buffer index

    UCA1IE |= UCTXIE;

    //    while (!(UCA1IFG & UCTXIFG));
    //    UCA1TXBUF = 0x0D;

    ignore_input_after_special = 1;

}


