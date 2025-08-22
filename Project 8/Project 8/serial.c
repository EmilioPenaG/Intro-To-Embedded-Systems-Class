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
 UCA0BRW = 17;               // Set baud rate to 460,800
 UCA0MCTLW = 0x4A00;         // Set modulation pattern for 460,800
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

 UCA1BRW = 17;               // Set baud rate to 460,800
 UCA1MCTLW = 0x4A00;         // Set modulation pattern for 460,800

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
//------------------------------------------------------------------------------

    switch(__even_in_range(UCA0IV,0x08)){
        case 0: break; //Vector 0 - no interrupt
        case 2: // Vector 2 - Rx1IFG
            receiver_valueA0 = UCA0RXBUF;
            ReceiverA0[receiver_writeA0++] = receiver_valueA0; // Add to Ring Buffer

            if(receiver_writeA0 >= sizeof(ReceiverA0)){
                        receiver_writeA0 = BEGINNING;  // Reset if necessary
                    }



        break;
        case 4: // Vector 4 - TX1IFG


            UCA0TXBUF = TransmitterA0[transmitter_readerA0];
            TransmitterA0[transmitter_readerA0++] = NULL;


                    if(transmitter_readerA0 >= sizeof(TransmitterA0)){
                        transmitter_readerA0 = BEGINNING;
                    }
                    if (TransmitterA0[transmitter_readerA0] == NULL) {
                        UCA0IE &= ~UCTXIE;
                        transmitter_readerA0 = BEGINNING;
                    }
                break;
        default:
            break;
    }
}
 //------------------------------------------------------------------------------


#pragma vector = EUSCI_A1_VECTOR
__interrupt void eUSCI_A1_ISR(void){ //This interrupt is the interrupt relating to serial communication port UCA1
//------------------------------------------------------------------------------
// Interrupt name: eUSCI_A1_ISR
// Description: This interrupt transmits and receives through UCA1
//------------------------------------------------------------------------------

    switch(__even_in_range(UCA1IV,0x08)){
        case 0: break; //Vector 0 - no interrupt
        case 2: // Vector 2 - Rx1IFG
            receiver_valueA1 = UCA1RXBUF;
            ReceiverA1[receiver_writeA1++] = receiver_valueA1; // Add to Ring Buffer

            if(receiver_writeA1 >= sizeof(ReceiverA1)){
                        receiver_writeA1 = BEGINNING;  // Reset if necessary
                    }



        break;
        case 4: // Vector 4 - TX1IFG


            UCA1TXBUF = TransmitterA1[transmitter_readerA1];
            TransmitterA1[transmitter_readerA1++] = NULL;


                    if(transmitter_readerA1 >= sizeof(TransmitterA1)){
                        transmitter_readerA1 = BEGINNING;
                    }
                    if (TransmitterA1[transmitter_readerA1] == '\r') {
                        UCA1IE &= ~UCTXIE;
                        transmitter_readerA1 = BEGINNING;
                    }
                break;
        default:
            break;
    }
}
 //------------------------------------------------------------------------------

void Receive_460800(void) {

    strcpy(Process_Buffer, ReceiverA0);

    update_display = TRUE;

}

void Receive_115200(void){

       strcpy(Process_Buffer, ReceiverA0);

       update_display = TRUE;


}

// Process_Buffer
void Process_Buffer_Call(void){

    if(receiver_writeA0 != read_Ptr){

        strcpy(display_line[0], " Received ");
        strcpy(display_line[1], "          ");


        display_changed = TRUE;

        Process_Buffer[read_Ptr] = ReceiverA0[read_Ptr];
        read_Ptr++;
        serial = DISPLAY_RECEIVE;

    }

//    if (read_Ptr >= sizeof(Process_Buffer) ) {
//        if (Process_Buffer[read_Ptr] == 10 || Process_Buffer[read_Ptr] == 13 || Process_Buffer[read_Ptr] == NULL) {
//                read_Ptr = BEGINNING;
//        }
//    }

}


