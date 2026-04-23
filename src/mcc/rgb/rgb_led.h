#ifndef RGB_LED_H
#define RGB_LED_H

#include <xc.h>
#include <stdint.h>

// PWM period value (must match MCC CCP1PRL setting)
#define RGB_PWM_PERIOD      4500U

// Initialize all three PWM channels
void RGB_LED_Init(void);

// Set color: each channel 0–255
void RGB_LED_SetColor(uint8_t r, uint8_t g, uint8_t b);

// Set color with gamma correction (perceptually linear)
void RGB_LED_SetColorGamma(uint8_t r, uint8_t g, uint8_t b);

// Convenience: set duty directly (0 – RGB_PWM_PERIOD)
void RGB_LED_SetDutyRaw(uint16_t red, uint16_t green, uint16_t blue);

#endif