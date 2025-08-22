
#ifndef INCLUDE_MOVEMENTS_C_
#define INCLUDE_MOVEMENTS_C_

#include  "msp430.h"
#include  <string.h>
#include  "Include\functions.h"
#include  "Include\LCD.h"
#include  "Include\ports.h"
#include  "Include\macros.h"
#include  "Include\variables.h"


//------------------------------------------------------------------------------
// Run Functions
//----------------------------------------------------------------------------


void Run_Go_Forward(void){

    CHECK();
    Forward_On();

}

void Run_Go_Backward(void){

    CHECK();
    Reverse_On();
}

void Run_Spin_Clockwise(void){

    CHECK();
    Spin_Clockwise_On();

}

void Run_Spin_CounterClockwise(void){

    CHECK();
    Spin_CounterClockwise_On();

}

//---------------------------------------------------------------------------------
// Cases
//--------------------------------------------------------------------------------------

void wait_case(void){
    if(time_change){
        time_change = 0;
        if(delay_start++ >= WAITING2START){
            delay_start = 0;
            state = START;
        }
    }
}

/////////////////////////////////////////////////////////////////////////////////

void end_case(void){
    Forward_Off();
    state = WAIT;
    event = NONE;
}

//------------------------------------------------------------------------------------
// Movements ON/Off
//--------------------------------------------------------------------------------
void Forward_On(void){

    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    RIGHT_FORWARD_SPEED = SLOW_RIGHT;

    LEFT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED  = SLOW_LEFT;

    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED = WHEEL_OFF;

}

void Forward_Off(void){

    RIGHT_FORWARD_SPEED = WHEEL_OFF;

    LEFT_FORWARD_SPEED = WHEEL_OFF;


    RIGHT_REVERSE_SPEED = WHEEL_OFF;

    LEFT_REVERSE_SPEED = WHEEL_OFF;
}

void Reverse_On(void){

    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    RIGHT_REVERSE_SPEED = SLOW_RIGHT;

    LEFT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED = SLOW_LEFT;

    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED = WHEEL_OFF;

}

void Reverse_Off(void){

    RIGHT_FORWARD_SPEED = WHEEL_OFF;

    LEFT_FORWARD_SPEED = WHEEL_OFF;


    RIGHT_REVERSE_SPEED = WHEEL_OFF;

    LEFT_REVERSE_SPEED = WHEEL_OFF;
}

void Spin_Clockwise_On(void){

    Left_Reverse_Off();
    Left_Forward_On();
    Right_Forward_Off();
    Right_Reverse_On();

}

void Spin_CounterClockwise_On(void){

    Right_Reverse_Off();
    Right_Forward_On();
    Left_Forward_Off();
    Left_Reverse_On();
}


void STOP(void){

    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED = WHEEL_OFF;
    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED = WHEEL_OFF;
}

void STOP_for_2(void) {

    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED = WHEEL_OFF;
    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED = WHEEL_OFF;

    // Wait for approximately 2 seconds (20 * 0.1 sec = 2 sec)
    STOP_counter = 0; // Reset the counter

    while (STOP_counter < 20) {

    }
}

void STOP_for_5(void) {

    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED = WHEEL_OFF;
    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED = WHEEL_OFF;

    // Wait for approximately 2 seconds (20 * 0.1 sec = 2 sec)
    STOP_counter = 0; // Reset the counter

    while (STOP_counter < 50) {

    }
}

//------------------------------------------------------------------------------
// Left/Right ON
//----------------------------------------------------------------------------

void Right_Forward_On(void){

    RIGHT_FORWARD_SPEED = SLOW;

}

void Left_Forward_On(void){

    LEFT_FORWARD_SPEED = SLOW;

}

void Right_Reverse_On(void){

    RIGHT_REVERSE_SPEED = SLOW;
}

void Left_Reverse_On(void){

    LEFT_REVERSE_SPEED = SLOW;

}

//----------------------------------------------------------------------------------
// Left/Right OFF
//----------------------------------------------------------------------------------
void Right_Forward_Off(void){

    RIGHT_FORWARD_SPEED = WHEEL_OFF;

}

void Left_Forward_Off(void){

    LEFT_FORWARD_SPEED = WHEEL_OFF;

}
void Right_Reverse_Off(void){

    RIGHT_REVERSE_SPEED = WHEEL_OFF;

}
void Left_Reverse_Off(void){

    LEFT_REVERSE_SPEED = WHEEL_OFF;

}

//-----------------------------------------------------------------------------------
// CHECK
//---------------------------------------------------------------------------------

void CHECK(void){

    if(((RIGHT_FORWARD_SPEED) != 0) && ((RIGHT_REVERSE_SPEED) != 0)){

        STOP();  // Stop the motor if both are high
        state_circle = DANGER;
        event = END_EVERYTHING;
        P1OUT &= ~RED_LED;  // Optionally, indicate an error with the LED

    }


    if(((LEFT_FORWARD_SPEED) != 0) && ((LEFT_REVERSE_SPEED) != 0)){

        STOP();  // Stop the motor if both are high
        state_circle = DANGER;
        event = END_EVERYTHING;
        P1OUT &= ~RED_LED;  // Optionally, indicate an error with the LED

    }

}

//------------------------------------------------------------------------
// Circle PROJ 7
//---------------------------------------------------------------------

void Run_Go_Circle(void){

    CHECK();
    Circle_On();

}

//-------------------------------------------------------------------

void Circle_On(void){

    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED = WHEEL_OFF;

    //RIGHT_FORWARD_SPEED = WHEEL_OFF;
    RIGHT_FORWARD_SPEED = CIRCLE_RIGHT;

    //LEFT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED = CIRCLE_LEFT;


    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED = WHEEL_OFF;

}

//-----------------------------------------------------------------------------
// FOR PROJECT 10
//-----------------------------------------------------------------------------

void Auto_On(void){

    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    RIGHT_FORWARD_SPEED = AUTO_RIGHT;

    LEFT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED = AUTO_LEFT;


    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED = WHEEL_OFF;


}


void Run_Go_Forward_FAST(void){

    CHECK();
    Forward_On_FAST();
    CHECK();

}

void Forward_On_FAST(void){

    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    RIGHT_FORWARD_SPEED = FAST_RIGHT;

    LEFT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED  = FAST_LEFT;

    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED = WHEEL_OFF;

}



void Run_Go_Backward_SLOW(void){

    CHECK();
    Reverse_On_SLOW();
}

void Reverse_On_SLOW(void){


    RIGHT_REVERSE_SPEED = SLOW_REVERSE;


    LEFT_REVERSE_SPEED = SLOW_REVERSE;

    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED = WHEEL_OFF;

    CHECK();
}
















#endif /* INCLUDE_MOVEMENTS_C_ */
