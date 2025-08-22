/*
 * variables.h
 *
 *  Created on: Sep 18, 2024
 *      Author: eapg_
 */

#ifndef INCLUDE_VARIABLES_H_
#define INCLUDE_VARIABLES_H_

  // Global Variables

volatile char slow_input_down;
extern char display_line[4][11];
extern char *display[4];
unsigned char display_mode;
extern volatile unsigned char display_changed;
extern volatile unsigned char update_display;
extern volatile unsigned int update_display_count;
extern volatile unsigned int Time_Sequence;
extern volatile char one_time;
unsigned int test_value;
char chosen_direction;
char change;
unsigned int wheel_move;
char forward;
extern volatile unsigned char start_moving;
extern volatile unsigned char moving;

unsigned int Last_Time_Sequence; // a variable to identify Time_Sequence has changed
unsigned int cycle_time; // is a new time base used to control making shapes
unsigned int time_change; // is an identifier that a change has occurred

unsigned int count_debounce_SW1;
unsigned int count_debounce_SW2;
unsigned int cycle_time;
unsigned int delay_start;
unsigned char event;
unsigned int left_motor_count;
unsigned int right_motor_count;
unsigned int okay_to_look_at_switch1;
unsigned int okay_to_look_at_switch2;
unsigned char state;
unsigned int segment_count;
unsigned int sw1_position;
unsigned int sw2_position;
unsigned int time_change;

unsigned char NUM8_State;

unsigned char menu_switch;

unsigned char TRIANGLE_State;
unsigned int total_TRIANGLE_count;

//////////
unsigned char port3;









#endif /* INCLUDE_VARIABLES_H_ */
