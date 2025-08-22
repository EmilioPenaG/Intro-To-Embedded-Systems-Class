/*
* macros.h
*/

#include  "Include\ports.h"

#ifndef INCLUDE_MACROS_H_
#define INCLUDE_MACROS_H_

#define ALWAYS                  (1)
#define RESET_STATE             (0)
#define RED_LED              (0x01) // RED LED 0
#define GRN_LED              (0x40) // GREEN LED 1
#define TEST_PROBE           (0x01) // 0 TEST PROBE
#define TRUE                 (0x01) //

// STATES ======================================================================
#define NONE                        ('N')
#define STRAIGHT                    ('L')
#define CIRCLE                      ('C')
#define NUM8                        ('8')
#define TRIANGLE                    ('T')
#define WAIT                        ('W')
#define START                       ('S')
#define RUN                         ('R')
#define END                         ('E')
#define WAITING2START               (250)

// Straight---------------------------------------------------------------------
#define WHEEL_COUNT_TIME            (10)
#define RIGHT_COUNT_TIME            (7)
#define LEFT_COUNT_TIME             (8)
#define TRAVEL_DISTANCE             (2)

// CIRCLE-------------------------------------------------------------------------
#define CIRCLE_WHEEL_COUNT_TIME            (25)
#define CIRCLE_RIGHT_COUNT_TIME            (2)
#define CIRCLE_LEFT_COUNT_TIME             (30)
#define CIRCLE_TRAVEL_DISTANCE             (50)

// NUM8-1----------------------------------------------------------------------------
#define NUM8_WHEEL_COUNT_TIME_1            (25)
#define NUM8_RIGHT_COUNT_TIME_1            (2)
#define NUM8_LEFT_COUNT_TIME_1             (30)
#define NUM8_TRAVEL_DISTANCE_1             (20)

// NUM8-2----------------------------------------------------------------------------
#define NUM8_WHEEL_COUNT_TIME_2            (25)
#define NUM8_RIGHT_COUNT_TIME_2            (30)
#define NUM8_LEFT_COUNT_TIME_2             (2)
#define NUM8_TRAVEL_DISTANCE_2             (12)

// TRIANGLE------------------------------------------------------------------------
#define TRIANGLE_WHEEL_COUNT_TIME            (25)
#define TRIANGLE_RIGHT_COUNT_TIME            (7)
#define TRIANGLE_LEFT_COUNT_TIME             (9)
#define TRIANGLE_TRAVEL_DISTANCE             (10)

// TURN --------------------------------------------------------------------------
#define TURN_WHEEL_COUNT_TIME            (30)
#define TURN_RIGHT_COUNT_TIME            (9)
#define TURN_LEFT_COUNT_TIME             (0)
#define TURN_TRAVEL_DISTANCE             (5)

// SWITCH---------------------------------------------------------------------
#define PRESSED                             (0)
#define RELEASED                            (1)
#define NOT_OKAY                            (0)
#define OKAY                                (1)

// BOUNCE-------------------------------------------------------------------
#define DEBOUNCE_RESTART                    (1)
#define DEBOUNCE_TIME                       (10)

// GPIO
#define USE_GPIO (0x00)
#define USE_SMCLK (0x01)

#endif /* INCLUDE_MACROS_H_ */
