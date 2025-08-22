/*
 * ports.c
 */

#include  "msp430.h"
#include  "Include\functions.h"
#include  "Include\LCD.h"
#include  "Include\ports.h"
#include  "Include\macros.h"


void Init_Ports(){
    Init_Port1();
    Init_Port2();
    Init_Port3();
    Init_Port4();
    Init_Port5();
    Init_Port6();
}


void Init_Port1(void){// Configure Port 1
//------------------------------------------------------------------------------
     P1OUT = 0x00; // P1 set Low
     P1DIR = 0x00; // Set P1 direction to output

     P1SEL0 &= ~RED_LED ; // RED_LED GPIO operation
     P1SEL1 &= ~RED_LED ; // RED_LED  GPIO operation
     P1OUT &= ~RED_LED ; // Initial Value = Low / Off
     P1DIR |= RED_LED ; // Direction = output

     P1SEL0 &= ~V_A1_SEEED ; // V_A1_SEEED GPIO operation
     P1SEL1 &= ~V_A1_SEEED ; // V_A1_SEEED  GPIO operation
     P1OUT |= V_A1_SEEED ; // Initial Value = Low / Off
     P1DIR &= ~V_A1_SEEED ; // Direction = input

     P1SEL0 &= ~V_DETECT_L ; // P1 GPIO operation
     P1SEL1 &= ~V_DETECT_L ; // P1GPIO operation
     P1OUT |= V_DETECT_L ; // Initial Value = Low / Off
     P1DIR &= ~V_DETECT_L ; // Direction = input

     P1SEL0 &= ~V_DETECT_R; // V_DETECT_R Operation
     P1SEL1 &= ~V_DETECT_R; // V_DETECT_R Operation
     P1OUT |= V_DETECT_R; // Configure pullup resistor
     P1DIR &= ~V_DETECT_R; // Direction = input

     P1SEL0 &= ~V_A4_SEEED; // V_A4_SEEED GPIO operation
     P1SEL1 &= ~V_A4_SEEED; // V_A4_SEEED GPIO operation
     P1OUT |= V_A4_SEEED; // Initial Value = Low / Off
     P1DIR &= ~V_A4_SEEED; // Direction = output

     P1SEL0 &= ~V_THUMB ; // V_THUMB GPIO operation
     P1SEL1 &= ~V_THUMB ; // GPIO operation
     P1OUT |= V_THUMB ; // Initial Value = High
     P1DIR &= ~V_THUMB ; // Direction = input

     P1SEL0 &= ~UCA0RXD; // UCA0RXD Clock operation
     P1SEL1 |= UCA0RXD; // UCA0RXD Clock operation

     P1SEL0 &= ~UCA0TXD; // UCA0TXD Clock operation
     P1SEL1 |= UCA0TXD; // UCA0TXD Clock operation
//------------------------------------------------------------------------
}


void Init_Port2(void){ // Configure Port 2
//------------------------------------------------------------------------------
     P2OUT = 0x00; // P2 set Low
     P2DIR = 0x00; // Set P2 direction to output

     P2SEL0 &= ~SLOW_CLK; // SLOW_CLK GPIO operation
     P2SEL1 &= ~SLOW_CLK; // SLOW_CLK GPIO operation
     P2OUT &= ~SLOW_CLK; // Initial Value = Low / Off
     P2DIR |= SLOW_CLK; // Direction = output

     P2SEL0 &= ~CHECK_BAT; // CHECK_BAT GPIO operation
     P2SEL1 &= ~CHECK_BAT; // CHECK_BAT GPIO operation
     P2OUT &= ~CHECK_BAT; // Initial Value = Low / Off
     P2DIR |= CHECK_BAT; // Direction = output

     P2SEL0 &= ~IR_LED; // P2_2 GPIO operation
     P2SEL1 &= ~IR_LED; // P2_2 GPIO operation
     P2OUT &= ~IR_LED; // Initial Value = Low / Off
     P2DIR |= IR_LED; // Direction = output

     P2SEL0 &= ~SW2; // SW1 set as I/0
     P2SEL1 &= ~SW2; // SW1 set as I/0
     P2DIR &= ~SW2; // SW1 Direction = input
     P2PUD |= SW2; // Configure pull-up resistor SW1
     P2REN |= SW2; // Enable pull-up resistor SW1
     P2IES |= SW2; // SW1 Hi/Lo edge interrupt
     P2IFG &= ~SW2; // IFG SW1 cleared
     P2IE |= SW2; // SW1 interrupt Enabled

     P2SEL0 &= ~IOT_RUN_RED; // IOT_RUN_CPU GPIO operation
     P2SEL1 &= ~IOT_RUN_RED; // IOT_RUN_CPU GPIO operation
     P2OUT &= ~IOT_RUN_RED; // Initial Value = Low / Off
     P2DIR |= IOT_RUN_RED; // Direction = output

     P2SEL0 &= ~DAC_ENB; // DAC_ENB GPIO operation
     P2SEL1 &= ~DAC_ENB; // DAC_ENB GPIO operation
     P2OUT |= DAC_ENB; // Initial Value = High
     P2DIR |= DAC_ENB; // Direction = output

     P2SEL0 &= ~LFXOUT; // LFXOUT Clock operation
     P2SEL1 |= LFXOUT; // LFXOUT Clock operation

     P2SEL0 &= ~LFXIN; // LFXIN Clock operation
     P2SEL1 |= LFXIN; // LFXIN Clock operation

 //------------------------------------------------------------------------------
}

void Init_Port3(void){ // Configure PORT 3
//-------------------------------------------------------------------------------
    P3OUT = 0x00; // P3 set Low
    P3DIR = 0x00; // Set P3 direction to output

    P3SEL0 &= ~TEST_PROBE; // TEST_PROBE GPIO operation
    P3SEL1 &= ~TEST_PROBE; // SLOW_CLK GPIO operation
    P3OUT &= ~TEST_PROBE; // Initial Value = Low / Off
    P3DIR |= TEST_PROBE; // Direction = output

    P3SEL0 &= ~OA2O; // CHECK_BAT GPIO operation
    P3SEL1 &= ~OA2O; // CHECK_BAT GPIO operation
    P3OUT &= ~OA2O; // Initial Value = Low / Off
    P3DIR |= OA2O; // Direction = output

    P3SEL0 &= ~OA2N; // P2_2 GPIO operation
    P3SEL1 &= ~OA2N; // P2_2 GPIO operation
    P3OUT &= ~OA2N; // Initial Value = Low / Off
    P3DIR |= OA2N; // Direction = output

    P3SEL0 &= ~OA2P; // SW2 Operation
    P3SEL1 &= ~OA2P; // SW2 Operation
    P3OUT |= OA2P; // Configure pullup resistor
    P3DIR &= ~OA2P; // Direction = input

    P3SEL0 &= ~SMCLK_OUT; // IOT_RUN_CPU GPIO operation
    P3SEL1 &= ~SMCLK_OUT; // IOT_RUN_CPU GPIO operation
    P3OUT &= ~SMCLK_OUT; // Initial Value = Low / Off
    P3DIR |= SMCLK_OUT; // Direction = output

    P3SEL0 &= ~DAC_CNTL; // DAC_ENB GPIO operation
    P3SEL1 &= ~DAC_CNTL; // DAC_ENB GPIO operation
    P3OUT |= DAC_CNTL; // Initial Value = High
    P3DIR |= DAC_CNTL; // Direction = output

    P3SEL0 &= ~IOT_LINK_GRN ; // IOT_LINK_GRN
    P3SEL1 &= ~IOT_LINK_GRN ; // IOT_LINK_GRN
    P3OUT &= ~IOT_LINK_GRN; // Initial Value = High
    P3DIR |= IOT_LINK_GRN; // Direction = output

    P3SEL0 &= ~IOT_EN; // IOT_EN
    P3SEL1 &= ~IOT_EN; // IOT_EN
    P3OUT &= ~IOT_EN; // Initial Value = High
    P3DIR |= IOT_EN; // Direction = output

}

void Init_Port4(void){ // Configure PORT 4
//------------------------------------------------------------------------------
    P4OUT = 0x00; // P4 set Low
    P4DIR = 0x00; // Set P4 direction to output

    P4SEL0 &= ~RESET_LCD; // RESET_LCD GPIO operation
    P4SEL1 &= ~RESET_LCD; // RESET_LCD GPIO operation
    P4OUT &= ~RESET_LCD; // Initial Value = Low / Off
    P4DIR |= RESET_LCD; // Direction = output

    P4SEL0 &= ~SW1; // SW1 set as I/0
    P4SEL1 &= ~SW1; // SW1 set as I/0
    P4DIR &= ~SW1; // SW1 Direction = input
    P4PUD |= SW1; // Configure pull-up resistor SW1
    P4REN |= SW1; // Enable pull-up resistor SW1
    P4IES |= SW1; // SW1 Hi/Lo edge interrupt
    P4IFG &= ~SW1; // IFG SW1 cleared
    P4IE |= SW1; // SW1 interrupt Enabled

    P4SEL0 |= UCA1TXD; // USCI_A1 UART operation
    P4SEL1 &= ~UCA1TXD; // USCI_A1 UA RT operation

    P4SEL0 |= UCA1RXD; // USCI_A1 UART operation
    P4SEL1 &= ~UCA1RXD; // USCI_A1 UART operation

    P4SEL0 &= ~UCB1_CS_LCD; // UCB1_CS_LCD GPIO operation
    P4SEL1 &= ~UCB1_CS_LCD; // UCB1_CS_LCD GPIO operation
    P4OUT |= UCB1_CS_LCD; // Set SPI_CS_LCD Off [High]
    P4DIR |= UCB1_CS_LCD; // Set SPI_CS_LCD direction to output

    P4SEL0 |= UCB1CLK; // UCB1CLK SPI BUS operation
    P4SEL1 &= ~UCB1CLK; // UCB1CLK SPI BUS operation

    P4SEL0 |= UCB1SIMO; // UCB1SIMO SPI BUS operation
    P4SEL1 &= ~UCB1SIMO; // UCB1SIMO SPI BUS operation

    P4SEL0 |= UCB1SOMI; // UCB1SOMI SPI BUS operation
    P4SEL1 &= ~UCB1SOMI; // UCB1SOMI SPI BUS operation
 //------------------------------------------------------------------------------
}


void Init_Port5(void){ // Configure PORT 5
//------------------------------------------------------------------------------
     P5OUT = 0x00; // P4 set Low
     P5DIR = 0x00; // Set P4 direction to output

     P5SEL0 &= ~V_BAT; // V_BAT Operation
     P5SEL1 &= ~V_BAT; // V_BAT Operation
     P5OUT |= V_BAT; // V_BAT
     P5DIR &= ~V_BAT; // Direction = input

     P5SEL0 &= ~V_5_0; // V_5_0 Operation
     P5SEL1 &= ~V_5_0; // V_5_0 Operation
     P5OUT |= V_5_0; // Configure pullup resistor
     P5DIR &= ~V_5_0; // Direction = input

     P5SEL0 &= ~V_DAC; // V_DAC Operation
     P5SEL1 &= ~V_DAC; // V_DAC Operation
     P5OUT |= V_DAC; // Configure pullup resistor
     P5DIR &= ~V_DAC; // Direction = input

     P5SEL0 &= ~V_3_3; // V_3_3 Operation
     P5SEL1 &= ~V_3_3; // V_3_3 Operation
     P5OUT |= V_3_3; // Configure pullup resistor
     P5DIR &= ~V_3_3; // Direction = input

     P5SEL0 &= ~IOT_BOOT; // IOT_BOOT Operation
     P5SEL1 &= ~IOT_BOOT; // IOT_BOOT Operation
     P5OUT |= IOT_BOOT; // Configure pullup resistor
     P5DIR &= ~IOT_BOOT; // Direction = input

 //------------------------------------------------------------------------------
}

void Init_Port6(void){ // Configure PORT 6
//---------------------------------------------------------------------
    P6OUT = 0x00;
    P6DIR = 0x00;

    P6SEL0 &= ~LCD_BACKLITE; // LCD_BACKLITEOperation
    P6SEL1 &= ~LCD_BACKLITE; // LCD_BACKLITE Operation
    P6OUT |= LCD_BACKLITE; // LCD_BACKLITE
    P6DIR |= LCD_BACKLITE; // Direction = output

    P6SEL0 &= ~R_FORWARD; // R_FORWARD Operation
    P6SEL1 &= ~R_FORWARD; // R_FORWARD Operation
    P6OUT &= ~R_FORWARD; // R_FORWARD
    P6DIR |= R_FORWARD; // Direction = output

    P6SEL0 &= ~L_FORWARD; // Set Select 0 For GP I/O
    P6SEL1 &= ~L_FORWARD; // Set Select 0 For GP I/O
    P6OUT &= ~L_FORWARD; // Set Port pin Low [Wheel Off]
    P6DIR |= L_FORWARD; // Set Direction to Output

    P6SEL0 &= ~R_REVERSE; // R_REVERSE Operation
    P6SEL1 &= ~R_REVERSE; // R_REVERSE Operation
    P6OUT &= ~R_REVERSE; // R_REVERSE
    P6DIR |= R_REVERSE; // Direction = output

    P6SEL0 &= ~L_REVERSE; // L_REVERSE Operation
    P6SEL1 &= ~L_REVERSE; // L_REVERSE Operation
    P6OUT &= ~L_REVERSE; // L_REVERSE off
    P6DIR |= L_REVERSE; // Direction = output

    P6SEL0 &= ~P6_5; // P6_5 Operation
    P6SEL1 &= ~P6_5; // P6_5 Operation
    P6OUT |= P6_5; // P6_5
    P6DIR &= ~P6_5; // Direction = input

    P6SEL0 &= ~GRN_LED; // GRN_LED Operation
    P6SEL1 &= ~GRN_LED; // GRN_LED Operation
    P6OUT &= ~GRN_LED; // GRN_LED
    P6DIR |= GRN_LED; // Direction = output


//-----------------------------------------------------------------
}
