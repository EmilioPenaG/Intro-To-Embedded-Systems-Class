/*
 * display.c
 */

//------------------------------------------------------------------------------
//
//  Description: This file contains the Controls Display Process
//
//  Emilio Pena
//  Sept 2024
//  Built with IAR Embedded Workbench Version: V7.3.1.3987 (6.40.1)
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

#include  "Include\macros.h"
#include  "Include\variables.h"

//-------------------------------------------

// Display Update Process
//Controls Display Process

void Display_Process(void){
  if(update_display){
    update_display = 0;
    if(display_changed){
      display_changed = 0;
      Display_Update(0,0,0,0);
    }
  }
}
