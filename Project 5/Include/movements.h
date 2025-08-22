/*
 * movements.h
 *
 *  Created on: Sep 26, 2024
 *      Author: eapg_
 */

#ifndef INCLUDE_MOVEMENTS_H_
#define INCLUDE_MOVEMENTS_H_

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

void start_case(void){
    cycle_time = 0;
    right_motor_count = 0;
    left_motor_count = 0;
    Forward_On();
    segment_count = 0;
    state = RUN;
}

/////////////////////////////////////////////////////////////////////////////////

void run_case(void){
    if(time_change){
        time_change = 0;
    if(segment_count <= TRAVEL_DISTANCE){
        if(right_motor_count++ >= RIGHT_COUNT_TIME){
            P6OUT &= ~R_FORWARD;
 }
        if(left_motor_count++ >= LEFT_COUNT_TIME){
            P6OUT &= ~L_FORWARD;
 }
        if(cycle_time >= WHEEL_COUNT_TIME){
            cycle_time = 0;
            right_motor_count = 0;
            left_motor_count = 0;
            segment_count++;
           Forward_On();
 }
 }  else{
     state = END;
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

    P6OUT |= L_FORWARD; // Set Port pin High [Wheel On]
    P6OUT |= R_FORWARD; // Set Port pin High [Wheel On]

}

void Forward_Off(void){

    P6OUT &= ~L_FORWARD; // Set Port pin High [Wheel Off]
    P6OUT &= ~R_FORWARD; // Set Port pin High [Wheel Off]

}

void Reverse_On(void){

    P6OUT |= L_REVERSE; // Set Port pin High [Wheel On]
    P6OUT |= R_REVERSE; // Set Port pin High [Wheel On]

}

void Reverse_Off(void){

    P6OUT &= ~L_REVERSE; // Set Port pin High [Wheel Off]
    P6OUT &= ~R_REVERSE; // Set Port pin High [Wheel Off]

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

    P6OUT &= ~L_FORWARD; // Set Port pin High [Wheel Off]
    P6OUT &= ~R_FORWARD; // Set Port pin High [Wheel Off]
    P6OUT &= ~L_REVERSE; // Set Port pin High [Wheel Off]
    P6OUT &= ~R_REVERSE; // Set Port pin High [Wheel Off]
}

//------------------------------------------------------------------------------
// Left/Right ON
//----------------------------------------------------------------------------

void Right_Forward_On(void){

    P6OUT |= R_FORWARD; // Set Port pin High [Wheel On]

}

void Left_Forward_On(void){

    P6OUT |= L_FORWARD; // Set Port pin High [Wheel On]

}

void Right_Reverse_On(void){

    P6OUT |= R_REVERSE; // Set Port pin High [Wheel On]

}

void Left_Reverse_On(void){

    P6OUT |= L_REVERSE; // Set Port pin High [Wheel On]

}

//----------------------------------------------------------------------------------
// Left/Right OFF
//----------------------------------------------------------------------------------
void Right_Forward_Off(void){

    P6OUT &= ~R_FORWARD; // Set Port pin High [Wheel Off]

}

void Left_Forward_Off(void){

    P6OUT &= ~L_FORWARD; // Set Port pin High [Wheel Off]

}
void Right_Reverse_Off(void){

    P6OUT &= ~R_REVERSE; // Set Port pin High [Wheel Off]

}
void Left_Reverse_Off(void){

    P6OUT &= ~L_REVERSE; // Set Port pin High [Wheel Off]

}

//-----------------------------------------------------------------------------------
// CHECK
//---------------------------------------------------------------------------------

void CHECK(void){

    if(((P6IN & L_FORWARD) != 0) && ((P6IN & L_REVERSE) != 0)){

        STOP();  // Stop the motor if both are high
        P1OUT &= ~RED_LED;  // Optionally, indicate an error with the LED

    }


    if(((P6IN & R_FORWARD) != 0) && ((P6IN & R_REVERSE) != 0)){

        STOP();  // Stop the motor if both are high
        P1OUT &= ~RED_LED;  // Optionally, indicate an error with the LED

    }

}

#endif /* INCLUDE_MOVEMENTS_H_ */
