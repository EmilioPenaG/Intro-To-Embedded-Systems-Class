/*
 * variables.h
 *
 *  Created on: Sep 18, 2024
 *      Author: eapg_
 */

#ifndef INCLUDE_VARIABLES_H_
#define INCLUDE_VARIABLES_H_

  // Global Variables

// Global Variables

volatile char slow_input_down;
extern char display_line[4][11];
extern char *display[4];
unsigned char display_mode;
extern volatile unsigned char display_changed;
extern volatile unsigned char update_display;
extern volatile unsigned int update_display_count;

volatile unsigned int Time_Sequence;
volatile unsigned char one_time;

unsigned int test_value;
char chosen_direction;
char change;
unsigned int wheel_move;

volatile char forward;  // Ensure forward is volatile to track movement direction
extern volatile unsigned char start_moving;  // Flag to indicate movement state
extern volatile unsigned char moving;         // Indicates if the car is moving

unsigned int Last_Time_Sequence; // A variable to identify if Time_Sequence has changed
unsigned int cycle_time;         // Used to control time intervals for movement
unsigned int time_change;        // Identifier for time change occurrence

unsigned int count_debounce_SW1; // Debounce counter for Switch 1
unsigned int count_debounce_SW2; // Debounce counter for Switch 2

unsigned int delay_start;          // Variable to manage delay start
unsigned int left_motor_count;     // Counter for left motor actions
unsigned int right_motor_count;    // Counter for right motor actions

// Switch state flags (volatile for ISR usage)
unsigned char okay_to_look_at_switch1; // Switch 1 state
unsigned char okay_to_look_at_switch2; // Switch 2 state

unsigned char state;               // Current state of the state machine
unsigned int segment_count;        // Segment counter for other potential logic

// Switch position states
unsigned char sw1_position;        // State of Switch 1
unsigned char sw2_position;        // State of Switch 2

// Event flag for state transitions
unsigned int event;               // Tracks the current event triggered
unsigned char menu_switch;         // Tracks the menu switch status
unsigned int calibration;

// ADC
volatile unsigned int ADC_Channel;
volatile unsigned char adc_char[4];
volatile unsigned int ADC_Left_Det;
volatile unsigned int ADC_Right_Det;
volatile unsigned int ADC_Thumb;

// STOP counter to make it stop

unsigned int STOP_counter;
unsigned int counter;

// Getting into Circle
unsigned int state_move;

// Doing the Circle
unsigned int state_circle;
unsigned int Circle_Timer;

// Screen Time
volatile unsigned int timer_display; // To count timer ticks for display updates

// Calibration
unsigned int Left_White;
unsigned int Right_White;

unsigned int Left_Black;
unsigned int Right_Black;

// Debounce
unsigned int SW1_counter_for_debounce;
unsigned int SW2_counter_for_debounce;

// Serial


// A0
volatile char ReceiverA0[16];      // Ring buffer for storing received data from UCA1
volatile unsigned int receiver_writeA0;            // Write index for USB_Ring_Rx, tracking next position for received data
volatile char receiver_valueA0;               // Holds the latest character received from UCA1 (USB data)
volatile char TransmitterA0[16];      // Ring buffer for storing received data
volatile unsigned int transmitter_readerA0;           // Index for reading data from IOT_Ring_Rx to transmit


// A1
volatile char ReceiverA1[16];      // Ring buffer for storing received data from UCA1
volatile unsigned int receiver_writeA1;            // Write index for USB_Ring_Rx, tracking next position for received data
volatile char receiver_valueA1;               // Holds the latest character received from UCA1 (USB data)
volatile char TransmitterA1[16];      // Ring buffer for storing received data
volatile unsigned int transmitter_readerA1;           // Index for reading data from IOT_Ring_Rx to transmit

char pb_index;

volatile char Process_Buffer[16];
volatile unsigned int read_Ptr;

unsigned int serial;

volatile char temp;


volatile char Temporary[16];

#endif /* INCLUDE_VARIABLES_H_ */
