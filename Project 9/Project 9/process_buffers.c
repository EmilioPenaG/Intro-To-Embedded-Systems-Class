//------------------------------------------------------------------------------
//
//  Description: This file contains the process Buffers
//
//  Emilio Pena
//  Sept 2024
//  Built with IAR Embedded Workbench Version: V7.3.1.3987 (6.40.1)
//------------------------------------------------------------------------------

#include  "msp430.h"
#include  "Include\macros.h"
#include  "Include\variables.h"
#include  "Include\ports.h"
#include   <stddef.h>
#include   <string.h>

void CHECK_VALUEA0(void){

    if(receiver_writeA0 != read_Ptr){
        Process_Buffer_ReceiverA0();
    }
}

void CHECK_VALUEA1(void){

    if(receiver_writeA1 != read_Ptr){
        Process_Buffer_ReceiverA1();
    }
}

//--------------------------------------------------------------------------
//  PROCESS BUFFERS UCA RX 0 & 1
//--------------------------------------------------------------------------
void Process_Buffer_ReceiverA0(void){

        Process_BufferA0[read_Ptr] = ReceiverA0[read_Ptr];
        read_Ptr++;

    if (read_Ptr >= sizeof(Process_BufferA0) ) {
        read_Ptr = BEGINNING;
    }

}

void Process_Buffer_ReceiverA1(void) {
    while (read_Ptr_A1 != receiver_writeA1) {
        char data = ReceiverA1[read_Ptr_A1];

        // Detect start of command with "^"
        if (data == '^') {
            command_mode = 1;
            read_Ptr_A1++;
            continue;
        }

        // Process command after "^"
        if (command_mode) {
            if (data == 'F') {
                IOT_select = 'F';
            } else if (data == 'S') {
                IOT_select = 'S';
            } else {
                special_function();  // Handle unrecognized command
            }
            // Exit command mode after handling a single command
            command_mode = 0;
            ignore_input_after_special = 0;
            new_data_ready = 0;// Ignore further inputs until reset
            break;
        }

        // Increment read pointer
        read_Ptr_A1++;
        if (read_Ptr_A1 >= sizeof(ReceiverA1)) {
            read_Ptr_A1 = 0;  // Wrap around if necessary
        }
    }

    // Reset data ready flag after processing
    new_data_ready = 0;
}






