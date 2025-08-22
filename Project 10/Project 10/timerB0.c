
#include  "msp430.h"
#include  "Include\macros.h"
#include  "Include\variables.h"
#include  "Include\ports.h"


//------------------------------------------------------------------------------
// Timer B0 initialization sets up both B0_0, B0_1-B0_2 and overflow
void Init_Timer_B0(void) {
    TB0CTL = TBSSEL__SMCLK;     // SMCLK source
    TB0CTL |= TBCLR;            // Resets TB0R, clock divider, count direction
    TB0CTL |= MC__CONTINOUS;    // Continuous up
    TB0CTL |= ID__2;            // Divide clock by 2
    TB0EX0 = TBIDEX__8;         // Divide clock by an additional 8
    TB0CCR0 = TB0CCR0_INTERVAL; // CCR0
    TB0CCTL0 |= CCIE;           // CCR0 enable interrupt
    TB0CCR1 = TB0CCR1_INTERVAL; // CCR1
    TB0CCTL1 |= CCIE;           // CCR1 enable interrupt
    TB0CCR2 = TB0CCR2_INTERVAL; // CCR2
    TB0CCTL2 |= CCIE;           // CCR2 enable interrupt
    TB0CTL &= ~TBIE;            // Disable Overflow Interrupt
    TB0CTL &= ~TBIFG;           // Clear Overflow Interrupt flag
}
//------------------------------------------------------------------------------

#pragma vector = TIMER0_B0_VECTOR
__interrupt void Timer0_B0_ISR(void){
//------------------------------------------------------------------------------
// TimerB0 0 Interrupt handler
//----------------------------------------------------------------------------

    update_display = TRUE;

// Counters

    counter++;

    IOT_Timer++;

    moving_counter++;

    STOP_counter++;

    Circle_Timer++;

    EXIT_counter++;

// Seconds Counter

        if (counter % 10 == 0) {
               timer_display++;
           }


TB0CCR0 += TB0CCR0_INTERVAL; // Add Offset to TBCCR0
//----------------------------------------------------------------------------
}
#pragma vector=TIMER0_B1_VECTOR
__interrupt void TIMER0_B1_ISR(void){
//----------------------------------------------------------------------------
// TimerB0 1 Overflow Interrupt Vector (TBIV) handler
//----------------------------------------------------------------------------
switch(__even_in_range(TB0IV,14)){
    case 0:
    break; // No interrupt

    case 2: // CCR1 not used

        SW1_counter_for_debounce++;

        TB0CCTL0 &= ~CCIE;
        if (SW1_counter_for_debounce >= 20){
            SW1_counter_for_debounce = 0;
            TB0CCTL0 |= CCIE;
            TB0CCTL1 &= ~CCIE;
            P4IFG &= ~SW1;
            P4IE |= SW1;
        }

    TB0CCR1 += TB0CCR1_INTERVAL; // Add Offset to TBCCR1

    break;

//------------------------------------------------------------------------------
// TimerB0 2, Overflow Interrupt Vector (TBIV) handler
//-------------------------------------------------------------------------------


    case 4: // CCR2 not used

        SW2_counter_for_debounce++;

        TB0CCTL0 &= ~CCIE;
        if (SW2_counter_for_debounce >= 20){
            SW2_counter_for_debounce = 0;
            TB0CCTL0 |= CCIE;
            TB0CCTL2 &= ~CCIE;
            P2IFG &= ~SW2;
            P2IE |= SW2;
        }


    TB0CCR2 += TB0CCR2_INTERVAL; // Add Offset to TBCCR2
    break;

    case 14: // overflow

    break;

    default: break;
}
//----------------------------------------------------------------------------
}

