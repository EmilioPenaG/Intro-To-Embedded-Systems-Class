/*
 * movements.h
 *
 *  Created on: Sep 26, 2024
 *      Author: eapg_
 */

#ifndef INCLUDE_MOVEMENTS_H_
#define INCLUDE_MOVEMENTS_H_

//------------------------------------------------------------------------------
// Shapes
//----------------------------------------------------------------------------

void Run_Straight(void){
    switch(state){
        case WAIT: // Begin
            wait_case();
            break; //
        case START: // Begin
            start_case();
            break; //
        case RUN: // Run
            run_case();
            break; //
        case END: // End
            end_case();
            break; //
        default: break;
       }
}

void Run_Circle(void){
    switch(state){
        case WAIT: // Begin
            wait_case();
            break; //
        case START: // Begin
            start_case();
            break; //
        case RUN: // Run
            run_circle_case();
            break; //
        case END: // End
            end_case();
            break; //
        default: break;
       }
}

void Run_Num8(void){
    switch(state){
        case WAIT: // Begin
            wait_case();
            break; //
        case START: // Begin
            start_case();
            break; //
        case RUN: // Run
            run_num8_case();
            break; //
        case END: // End
            end_case();
            break; //
        default: break;
       }
}

void Run_Triangle(void){
    switch(state){
        case WAIT: // Begin
            wait_case();
            break; //
        case START: // Begin
            start_case();
            break; //
        case RUN: // Run
            run_triangle_case();
            break; //
        case END: // End
            end_case();
            break; //
        default: break;
       }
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

void run_circle_case(void){
    if(time_change){
        time_change = 0;
    if(segment_count <= CIRCLE_TRAVEL_DISTANCE){
        if(right_motor_count++ >= CIRCLE_RIGHT_COUNT_TIME){
            P6OUT &= ~R_FORWARD;
 }
        if(left_motor_count++ >= CIRCLE_LEFT_COUNT_TIME){
            P6OUT &= ~L_FORWARD;
 }
        if(cycle_time >= CIRCLE_WHEEL_COUNT_TIME){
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

void run_num8_case(void){
    if(time_change){
        time_change = 0;
        if(NUM8_State == 0){
    if(segment_count <= NUM8_TRAVEL_DISTANCE_1){

        if(right_motor_count++ >= NUM8_RIGHT_COUNT_TIME_1){
            P6OUT &= ~R_FORWARD;}

        if(left_motor_count++ >= NUM8_LEFT_COUNT_TIME_1){
            P6OUT &= ~L_FORWARD;}

        if(cycle_time >= NUM8_WHEEL_COUNT_TIME_1){
            cycle_time = 0;
            right_motor_count = 0;
            left_motor_count = 0;
            segment_count++;
           Forward_On();}
        }
    else{
        segment_count = 0;
        NUM8_State = 1;}

}
        if(NUM8_State == 1){
            if(segment_count <= NUM8_TRAVEL_DISTANCE_2){

                if(right_motor_count++ >= NUM8_RIGHT_COUNT_TIME_2){
                    P6OUT &= ~R_FORWARD;}

                if(left_motor_count++ >= NUM8_LEFT_COUNT_TIME_2){
                    P6OUT &= ~L_FORWARD;}

                if(cycle_time >= NUM8_WHEEL_COUNT_TIME_2){
                    cycle_time = 0;
                    right_motor_count = 0;
                    left_motor_count = 0;
                    segment_count++;
                   Forward_On();}

                }
            else{
                segment_count = 0;
                NUM8_State = 2;}

}
        if(NUM8_State == 2){
            if(segment_count <= NUM8_TRAVEL_DISTANCE_1){

                if(right_motor_count++ >= NUM8_RIGHT_COUNT_TIME_1){
                    P6OUT &= ~R_FORWARD;}

                if(left_motor_count++ >= NUM8_LEFT_COUNT_TIME_1){
                    P6OUT &= ~L_FORWARD;}

                if(cycle_time >= NUM8_WHEEL_COUNT_TIME_1){
                    cycle_time = 0;
                    right_motor_count = 0;
                    left_motor_count = 0;
                    segment_count++;
                   Forward_On();}

                }
            else{
                segment_count = 0;
                NUM8_State = 3;}

}
        if(NUM8_State == 3){
            if(segment_count <= NUM8_TRAVEL_DISTANCE_2){

                if(right_motor_count++ >= NUM8_RIGHT_COUNT_TIME_2){
                    P6OUT &= ~R_FORWARD;}

                if(left_motor_count++ >= NUM8_LEFT_COUNT_TIME_2){
                    P6OUT &= ~L_FORWARD;}

                if(cycle_time >= NUM8_WHEEL_COUNT_TIME_2){
                    cycle_time = 0;
                    right_motor_count = 0;
                    left_motor_count = 0;
                    segment_count++;
                   Forward_On();}

                }
            else{
                segment_count = 0;
                state = END;
                NUM8_State = 0;

                }

}



 }
}

/////////////////////////////////////////////////////////////////////////////////

void run_triangle_case(void){
    if(time_change){
        time_change = 0;
        if(TRIANGLE_State == 0){// STRAIGHT
    if(segment_count <= TRIANGLE_TRAVEL_DISTANCE){

        if(right_motor_count++ >= TRIANGLE_RIGHT_COUNT_TIME){
            P6OUT &= ~R_FORWARD;}

        if(left_motor_count++ >= TRIANGLE_LEFT_COUNT_TIME){
            P6OUT &= ~L_FORWARD;}

        if(cycle_time >= TRIANGLE_WHEEL_COUNT_TIME){
            cycle_time = 0;
            right_motor_count = 0;
            left_motor_count = 0;
            segment_count++;
           Forward_On();}

        }
    else{
        segment_count = 0;
        TRIANGLE_State = 1;}

}
        if(TRIANGLE_State == 1){// TURN
            if(segment_count <= TURN_TRAVEL_DISTANCE){

                if(right_motor_count++ >= TURN_RIGHT_COUNT_TIME){
                    P6OUT &= ~R_FORWARD;}

                if(left_motor_count++ >= TURN_LEFT_COUNT_TIME){
                    P6OUT &= ~L_FORWARD;}

                if(cycle_time >= TURN_WHEEL_COUNT_TIME){
                    cycle_time = 0;
                    right_motor_count = 0;
                    left_motor_count = 0;
                    segment_count++;
                   Forward_On();}


                }
            else{
                segment_count = 0;
                TRIANGLE_State = 0;
                total_TRIANGLE_count++;
                                }

}

                if(total_TRIANGLE_count > 6){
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

////////////////////////////////////////////////////////////////////////////////

void Forward_On(void){

    P6OUT |= L_FORWARD; // Set Port pin High [Wheel On]
    P6OUT |= R_FORWARD; // Set Port pin High [Wheel On]

}

void Forward_Off(void){

    P6OUT &= ~L_FORWARD; // Set Port pin High [Wheel Off]
    P6OUT &= ~R_FORWARD; // Set Port pin High [Wheel Off]

}

#endif /* INCLUDE_MOVEMENTS_H_ */
