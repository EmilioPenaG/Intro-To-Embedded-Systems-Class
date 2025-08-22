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
#define TEST5                       ('5')
#define PAUSE                       ('P')
#define GO_FORWARD                  ('GF')
#define GO_BACKWARD                 ('GB')
#define SPIN_CLOCKWISE              ('SC')
#define SPIN_COUNTERCLOCKWISE       ('SCC')
#define WAIT                        ('W')
#define START                       ('S')
#define RUN                         ('R')
#define END                         ('E')
#define WAITING2START               (250)

// FORWARD---------------------------------------------------------------------
#define WHEEL_COUNT_TIME            (10)
#define RIGHT_COUNT_TIME            (7)
#define LEFT_COUNT_TIME             (8)
#define TRAVEL_DISTANCE             (2)

// SWITCH---------------------------------------------------------------------
#define PRESSED                             (0)
#define RELEASED                            (1)
#define NOT_OKAY                            (0)
#define OKAY                                (1)

// BOUNCE-------------------------------------------------------------------
#define DEBOUNCE_RESTART                    (1)
#define DEBOUNCE_TIME                       (10)

// INTERRUPT----------------------------------------------------------------
#define TB0CCR0_INTERVAL        (50000) // 8,000,000 / 2 / 8 / (1 / 0.1sec)
#define TB0CCR1_INTERVAL        (50000)
#define TB0CCR2_INTERVAL        (50000)

// MOVEMENT STATE
#define START_STOP                  (0)
#define MOVE_FORWARD                (1)
#define LOOK_FOR_LINE               (2)
#define ALIGN_1                     (3)
#define ALIGN_2                     (4)
#define PAUSE_3                     (5)
#define SP_CLOCKWISE                (6)
#define PAUSE_4                     (7)
#define SP_COUNTERCLOCKWISE         (8)
#define PAUSE_5                     (9)
#define FINISHED                    (10)

// DISPLAY----------------
#define ADC_VALUE_LENGTH            (4)
#define DISPLAY_WIDTH               (11)

// MAGIC NUMBERS

#define FORWARD_THRESHOLD       (62)
#define STOP_THRESHOLD          (64)

// TIMER B3
#define WHEEL_OFF               (0)
#define VERY_SLOW               (2000)
#define SLOW                    (4000)
#define FAST                    (50000)
#define PERCENT_100             (50000)
#define PERCENT_80              (45000)





#endif /* INCLUDE_MACROS_H_ */
