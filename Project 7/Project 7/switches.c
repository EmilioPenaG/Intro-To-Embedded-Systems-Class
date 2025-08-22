/*
 * switch.c
 *
 *  Created on: Sep 25, 2024
 *      Author: eapg_
 */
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


//------------------------------------------------------------------------------
void Switches_Process(void){
//------------------------------------------------------------------------------
// This function calls the individual Switch Functions
//------------------------------------------------------------------------------
 Switch1_Process();
 Switch2_Process();
}

//------------------------------------------------------------------------------
void Switch1_Process(void){
//------------------------------------------------------------------------------
// Switch 1 Configurations
//------------------------------------------------------------------------------
 if (okay_to_look_at_switch1 && sw1_position){
     if (!(P4IN & SW1)){
         sw1_position = PRESSED;
         okay_to_look_at_switch1 = NOT_OKAY;
         count_debounce_SW1 = DEBOUNCE_RESTART;

         menu_switch++;
         if (menu_switch == 0){
              strcpy(display_line[0], "          ");
              strcpy(display_line[1], "          ");
              strcpy(display_line[2], "          ");
              strcpy(display_line[3], "          ");
                                       }

         if (menu_switch == 1){
             strcpy(display_line[0], "          ");
             strcpy(display_line[1], "          ");
             strcpy(display_line[2], "          ");
             strcpy(display_line[3], "  TEST 7  ");
                              }

         if (menu_switch == 2){
             strcpy(display_line[0], "          ");
             strcpy(display_line[1], "          ");
             strcpy(display_line[2], "          ");
             strcpy(display_line[3], "  WHITE?  ");

         }

         if (menu_switch == 3){
             strcpy(display_line[0], "          ");
             strcpy(display_line[1], "          ");
             strcpy(display_line[2], "          ");
             strcpy(display_line[3], "  BLACK?  ");

         }

         if (menu_switch > 3){

             menu_switch = 0;
         }

         }
     }


 if (count_debounce_SW1 <= DEBOUNCE_TIME){
     count_debounce_SW1++;}

 else{
     okay_to_look_at_switch1 = OKAY;
     if (P4IN & SW1){
     sw1_position = RELEASED;}
     }
}
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
void Switch2_Process(void){
//------------------------------------------------------------------------------
// Switch 2 Configurations
//------------------------------------------------------------------------------
if (okay_to_look_at_switch2 && sw2_position){
    if (!(P2IN & SW2)){
        sw2_position = PRESSED;
        okay_to_look_at_switch2 = NOT_OKAY;
        count_debounce_SW2 = DEBOUNCE_RESTART;

        if
                (menu_switch == 1){

                event = TRUE;

        }

        if
                (menu_switch == 2){

                         strcpy(display_line[0], "          ");
                         strcpy(display_line[1], "          ");
                         strcpy(display_line[2], "          ");
                         strcpy(display_line[3], " WHITE: Y ");


        }

        if
                (menu_switch == 3){

                         strcpy(display_line[0], "          ");
                         strcpy(display_line[1], "          ");
                         strcpy(display_line[2], "          ");
                         strcpy(display_line[3], " BLACK: Y ");
        }

             }
    }

    if (count_debounce_SW2 <= DEBOUNCE_TIME){
        count_debounce_SW2++;
    }
    else{
        okay_to_look_at_switch2 = OKAY;
        if (P2IN & SW2){
            sw2_position = RELEASED;
        }
    }
}
//------------------------------------------------------------------------------
