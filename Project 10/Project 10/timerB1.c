/*
 * timerB1.c
 */

#include  "msp430.h"
#include  "Include\macros.h"
#include  "Include\variables.h"
#include  "Include\ports.h"

//------------------------------------------------------------------------------
// Timer B0 initialization sets up both B0_0, B0_1-B0_2 and overflow
void Init_Timer_B1(void) {
    TB1CTL = TBSSEL__SMCLK;     // SMCLK source
    TB1CTL |= TBCLR;            // Resets TB0R, clock divider, count direction
    TB1CTL |= MC__CONTINOUS;    // Continuous up
    TB1CTL |= ID__2;            // Divide clock by 2
    TB1EX0 = TBIDEX__8;         // Divide clock by an additional 8
    TB1CCR0 = TB1CCR0_INTERVAL; // CCR0
    TB1CCTL0 |= CCIE;           // CCR0 enable interrupt
                                // TB0CCR1 = TB0CCR1_INTERVAL; // CCR1
                                // TB0CCTL1 |= CCIE; // CCR1 enable interrupt
                                // TB0CCR2 = TB0CCR2_INTERVAL; // CCR2
                                // TB0CCTL2 |= CCIE; // CCR2 enable interrupt
    TB1CTL &= ~TBIE;            // Disable Overflow Interrupt
    TB1CTL &= ~TBIFG;           // Clear Overflow Interrupt flag
}
//------------------------------------------------------------------------------

#pragma vector = TIMER1_B0_VECTOR
__interrupt void Timer1_B0_ISR(void){
//------------------------------------------------------------------------------
// TimerB1 0 Interrupt handler
//----------------------------------------------------------------------------

    ADCCTL0 |= ADCENC; // Enable Conversions
    ADCCTL0 |= ADCSC; // Enable ADC Interrupt


TB1CCR0 += TB1CCR0_INTERVAL; // Add Offset to TBCCR0
//----------------------------------------------------------------------------
}




