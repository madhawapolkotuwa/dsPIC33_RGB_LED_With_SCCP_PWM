/*
Author: Madhawa Polkotuwa (MP Coding)
Project: RGB RED control using PWM (SCCP1)
*/

#include "mcc_generated_files/system/system.h"
#include "rgb/rgb_led.h"

#define     FCY 90000000UL  // Instruction frequency = Fosc/2 = 90 MHz for delay

#include <libpic30.h> // for __delay_ms and __delay_us

/*
    Main application
*/

int main(void)
{
    SYSTEM_Initialize();
    RGB_LED_Init();

    while(1)
    {
        // --- Basic color test ---
        RGB_LED_SetColorGamma(255,   0,   0);  __delay_ms(1000); // Red
        RGB_LED_SetColorGamma(  0, 255,   0);  __delay_ms(1000); // Green
        RGB_LED_SetColorGamma(  0,   0, 255);  __delay_ms(1000); // Blue
        RGB_LED_SetColorGamma(255, 255,   0);  __delay_ms(1000); // Yellow
        RGB_LED_SetColorGamma(  0, 255, 255);  __delay_ms(1000); // Cyan
        RGB_LED_SetColorGamma(255,   0, 255);  __delay_ms(1000); // Magenta
        RGB_LED_SetColorGamma(255, 255, 255);  __delay_ms(1000); // White
        RGB_LED_SetColorGamma(  0,   0,   0);  __delay_ms(500);  // Off
    }    
}