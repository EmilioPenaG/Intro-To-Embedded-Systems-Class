/*
 * interrupt.c
 *
 *  Created on: Oct 14, 2024
 *      Author: eapg_
 */

#include  "msp430.h"
#include  "Include\ports.h"
#include  "Include\macros.h"
#include  "Include\variables.h"

#pragma vector=ADC_VECTOR
__interrupt void ADC_ISR(void){
 switch(__even_in_range(ADCIV,ADCIV_ADCIFG)){

     case ADCIV_NONE:
     break;

     case ADCIV_ADCOVIFG: // When a conversion result is written to the ADCMEM0
     // before its previous conversion result was read.
     break;

     case ADCIV_ADCTOVIFG: // ADC conversion-time overflow
     break;

     case ADCIV_ADCHIIFG: // Window comparator interrupt flags
     break;

     case ADCIV_ADCLOIFG: // Window comparator interrupt flag
     break;

     case ADCIV_ADCINIFG: // Window comparator interrupt flag
     break;

     case ADCIV_ADCIFG: // ADCMEM0 memory register is loaded with the conversion result
     ADCCTL0 &= ~ADCENC; // Disable Conversion.
     switch (ADC_Channel++){

         case 0x00: // ADC_Left_Det
         ADCMCTL0 &= ~ADCINCH_2; // Last channel A2
         ADCMCTL0 |= ADCINCH_3; // Next channel A3
         ADC_Left_Det = ADCMEM0; // Channel A2
         ADC_Left_Det = ADC_Left_Det >> 2;
         ADC_Channel = 0x01;
         ADCCTL0 |= ADCSC; // Start next sample

         break;

         case 0x01: // ADC_Right_Det
         ADCMCTL0 &= ~ADCINCH_3; // Last channel A3
         ADCMCTL0 |= ADCINCH_5; // Next channel A5
         ADC_Right_Det = ADCMEM0; // Channel A3
         ADC_Right_Det = ADC_Right_Det >> 2;
         ADC_Channel = 0x02;
         ADCCTL0 |= ADCSC; // Start next sample

         break;

         case 0x02: // ADC_Thumb Wheel
         ADCMCTL0 &= ~ADCINCH_5; // Last channel A5
         ADCMCTL0 |= ADCINCH_2; // Next channel A2
         ADC_Thumb = ADCMEM0; // Channel A5
         ADC_Thumb = ADC_Thumb >> 2;
         ADC_Channel= 0x00;


         break;

         default:
         break;
         }
         ADCCTL0 |= ADCENC; // Enable Conversions
         break;

         // ADCCTL0 |= ADCSC; // Start next sample

     default:
     break;
 }
}


