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
#define PAUSE                       ('P')
#define WAIT                        ('W')
#define START                       ('S')
#define RUN                         ('R')
#define END                         ('E')
#define WAITING2START               (250)

#define FORWARD                        ('F')
#define BACKWARDS                      ('B')
#define RIGHT                          ('R')
#define LEFT                           ('L')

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

// INTERRUPT===============================================================
#define TB0CCR0_INTERVAL        (50000) // 8,000,000 / 2 / 8 / (1 / 0.1sec)
#define TB0CCR1_INTERVAL        (5000)
#define TB0CCR2_INTERVAL        (5000)

#define TB1CCR0_INTERVAL        (3300) // 8,000,000 / 2 / 8 / (1 / 0.05sec)

//=========================================================================

// MOVEMENT STATE--------------------------------------------------------
#define START_STOP                  (0)
#define MOVE_FORWARD                (1)
#define LOOK_FOR_LINE               (2)
#define ALIGN_1                     (3)
#define ALIGN_2                     (4)
#define FOLLOW_CIRCLE               (5)
#define TURN_TO_MIDDLE              (6)
#define MOVE_MIDDLE                 (7)
#define END_7                       (8)

// DISPLAY---------------------------------------------------------------
#define ADC_VALUE_LENGTH            (4)
#define DISPLAY_WIDTH               (11)

// MAGIC NUMBERS---------------------------------------------------------
#define FORWARD_THRESHOLD       (70)
#define STOP_THRESHOLD          (90)
#define CIRCLE_THRESHOLD        (300)

// TIMER B3-------------------------------------------------------------
#define WHEEL_OFF               (0)
#define VERY_SLOW               (7000)
#define SLOW                    (10000)
#define FAST                    (50000)
#define PERCENT_100             (50000)
#define PERCENT_80              (45000)

// CIRCLE PROJ 7-------------------------------------------------------
// STATES
#define START_CIRCLE                (0)
#define MOVE_FORWARD_CIRCLE         (1)
#define CORRECT_RIGHT               (2)
#define CORRECT_LEFT                (3)
#define FINISH                      (4)

// SPEEDS--------------------------------------------------------------
#define CIRCLE_RIGHT                (6400)
#define CIRCLE_LEFT                 (9000)

// LINE IDENTIFIER FOR WHEN IN LINE
#define IF_ON_BLACK                 (95)
// LINE IDENTIFIER FOR WHEN NOT IN LINE
#define IF_ON_WHITE                 (85)

// COUNTER-----------------------------------------------------------
#define TWO_CIRCLES                 (350)
#define IN_TIME_SPIN                (7)
#define IN_TIME                     (17)
#define OUT_TIME                    (20)

// CALIBRATION-------------------------------------------------------

#define WHITE_CAL                   (1)
#define NEXT                        (2)
#define BLACK_CAL                   (3)

// SERIAL-----------------------------------------------------------
#define BEGINNING                   (0)
#define RECEIVE                     (1)
#define RECEIVE2                    (2)
#define BUFFER_CALL                 (3)
#define TRANSMIT                    (4)
#define DISPLAY_CAR                 (5)
#define TEMP                        (6)
#define CLEAR                       (7)
#define FINAL                       (8)

// IOT TIMER-----------------------------------------------------------
#define STOPSAVESET                 (50)
#define UPDATECONNECTION            (60)
#define CONFIGPORT                  (80)
#define SSIDSET                     (100)
#define IPADD                       (120)

//  IOT DISPLAY--------------------------------------------------------
#define SSID_display                (1)
#define IP_display                  (2)

// CHECK===============================================================
#define END_EVERYTHING              (30)
//====================================================================+

#endif /* INCLUDE_MACROS_H_ */
