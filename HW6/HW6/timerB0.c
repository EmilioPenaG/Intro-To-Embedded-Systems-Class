
#include  "msp430.h"
#include  "Include\macros.h"
#include  "Include\variables.h"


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
    display_counter++;

    LCD_counter++;

    if(display_counter == 2){

        display_counter = 0;
        update_display = TRUE;
        display_changed = TRUE;
    }

    if(LCD_counter == 2){

        LCD_counter = 0;        // Reset for next count
        P6OUT ^= LCD_BACKLITE;  // Flip State of LCD_BACKLITE
     }


        update_display = TRUE;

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

        P6OUT &= ~LCD_BACKLITE;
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

        P6OUT &= ~LCD_BACKLITE;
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

#pragma vector=PORT4_VECTOR
__interrupt void switch1_interrupt(void) {
// Switch 1
    if (P4IFG & SW1) {

        SW1_counter_for_debounce = 0;
        P4IE &= ~SW1;       // 1. Disable Switch 1
        P4IFG &= ~SW1;       // 2. Clear Switch 1 Flag
        TB0CCTL1 |= CCIE;    // 5. Enable TimerB0_1


        P6OUT &= ~LCD_BACKLITE;


}
//------------------------------------------------------------------------------
}
//------------------------------------------------------------------------------
// Port 2 interrupt for switch 2, it is disabled for the duration
// of the debounce time. Debounce time is set for 1 second
#pragma vector=PORT2_VECTOR
__interrupt void switch2_interrupt(void) {
// Switch 2
    if (P2IFG & SW2) {

        SW2_counter_for_debounce = 0;
        P2IE &= ~SW2;       // 1. Disable Switch 2
        P2IFG &= ~SW2;       // 2. Clear Switch 2 Flag
        TB0CCTL2 |= CCIE;     // 5. Enable TimerB0_2


        P6OUT &= ~LCD_BACKLITE;
}
//------------------------------------------------------------------------------
}

