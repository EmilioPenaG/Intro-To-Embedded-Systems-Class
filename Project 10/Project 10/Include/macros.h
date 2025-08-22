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

#define TB1CCR0_INTERVAL        (2000) // 8,000,000 / 2 / 8 / (1 / 0.05sec)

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
#define NEIN                        (9)

// DISPLAY---------------------------------------------------------------
#define ADC_VALUE_LENGTH            (4)
#define DISPLAY_WIDTH               (11)

// MAGIC NUMBERS---------------------------------------------------------
#define FORWARD_THRESHOLD       (87)
#define STOP_THRESHOLD          (100)
#define CIRCLE_THRESHOLD        (300)

// TIMER B3-------------------------------------------------------------
#define WHEEL_OFF               (0)
#define VERY_SLOW               (5500)
#define SLOW                    (6000) //6000 before
#define FAST                    (50000)
#define FAST_RIGHT              (15000)
#define FAST_LEFT               (15937)
#define PERCENT_100             (50000)
#define PERCENT_80              (45000)
#define SLOW_RIGHT              (8000)//Left Wheel
#define SLOW_LEFT               (9516)//Right Wheel
#define SLOW_REVERSE            (5000)

// CIRCLE PROJ 7-------------------------------------------------------
// STATES
#define START_CIRCLE                (0)
#define MOVE_FORWARD_CIRCLE         (1)
#define CORRECT_RIGHT               (2)
#define CORRECT_LEFT                (3)
#define BREAK                       (4)
#define DANGER                      (5)

// SPEEDS--------------------------------------------------------------
#define CIRCLE_RIGHT                (6000)
#define CIRCLE_LEFT                 (6375)
//#define CIRCLE_RIGHT                (13000)//testing
//#define CIRCLE_LEFT                 (13000)//testing
#define AUTO_RIGHT                  (12000)//1.57 12000
#define AUTO_LEFT                   (12100) //1.52 V 11000 //1.57 V 12000

// LINE IDENTIFIER FOR WHEN IN LINE
#define IF_ON_BLACK                 (330)
// LINE IDENTIFIER FOR WHEN NOT IN LINE
#define IF_ON_WHITE                 (93)

///////////////////////////////////////////////////////////////////
// TEST VALUES
#define WHITE_MIN                   (50)
#define WHITE_MAX                   (380)//300
#define BLACK_MIN                   (430)// 430
#define BLACK_MAX                   (900)
#define MEGA_SLOW                   (4000)
/////////////////////////////////////////////////////////////////

// COUNTER-----------------------------------------------------------
#define TWO_CIRCLES                 (380)
#define IN_TIME_SPIN                (7)
#define IN_TIME                     (17)
#define OUT_TIME_1                  (26)
#define OUT_TIME_2                  (20)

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
#define REST                        (130)

//  IOT DISPLAY--------------------------------------------------------
#define SSID_display                (1)
#define IP_display                  (2)

// CHECK===============================================================
#define END_EVERYTHING              (30)
//====================================================================+

#endif /* INCLUDE_MACROS_H_ */
