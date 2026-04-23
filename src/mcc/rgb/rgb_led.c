#include "rgb_led.h"
#include "../mcc_generated_files/pwm/sccp1.h"   // MCC generated
#include "../mcc_generated_files/pwm/sccp2.h"   // MCC generated
#include "../mcc_generated_files/pwm/sccp3.h"   // MCC generated

// ---------------------------------------------------------------------------
// Gamma correction table (8-bit input → PWM count output)
// Precomputed: out = round((in/255)^2.2 * RGB_PWM_PERIOD)
// ---------------------------------------------------------------------------
static const uint16_t gamma_table[256] = {
       0,    0,    0,    0,    1,    1,    1,    2,    2,    3,
       3,    4,    5,    6,    7,    8,    9,   11,   12,   14,
      15,   17,   19,   21,   23,   25,   28,   30,   33,   36,
      38,   41,   44,   48,   51,   55,   58,   62,   66,   70,
      75,   79,   84,   88,   93,   98,  103,  109,  114,  120,
     126,  132,  138,  144,  151,  157,  164,  171,  178,  185,
     193,  200,  208,  216,  224,  232,  241,  249,  258,  267,
     276,  285,  295,  304,  314,  324,  334,  344,  355,  365,
     376,  387,  398,  409,  421,  432,  444,  456,  468,  480,
     493,  505,  518,  531,  544,  558,  571,  585,  599,  613,
     627,  642,  656,  671,  686,  701,  716,  732,  747,  763,
     779,  795,  812,  828,  845,  862,  879,  896,  914,  931,
     949,  967,  985, 1004, 1022, 1041, 1060, 1079, 1098, 1118,
    1138, 1158, 1178, 1198, 1219, 1239, 1260, 1281, 1302, 1324,
    1346, 1367, 1389, 1412, 1434, 1457, 1480, 1503, 1526, 1549,
    1573, 1597, 1621, 1645, 1669, 1694, 1719, 1744, 1769, 1794,
    1820, 1845, 1871, 1897, 1924, 1950, 1977, 2004, 2031, 2058,
    2086, 2113, 2141, 2169, 2198, 2226, 2255, 2284, 2313, 2342,
    2372, 2401, 2431, 2461, 2492, 2522, 2553, 2584, 2615, 2646,
    2678, 2709, 2741, 2773, 2806, 2838, 2871, 2904, 2937, 2970,
    3004, 3037, 3071, 3105, 3140, 3174, 3209, 3244, 3279, 3314,
    3349, 3385, 3421, 3457, 3493, 3530, 3566, 3603, 3640, 3677,
    3715, 3752, 3790, 3828, 3867, 3905, 3944, 3983, 4022, 4061,
    4100, 4140, 4180, 4220, 4260, 4300, 4341, 4382, 4423, 4464,
    4500, 4500, 4500, 4500, 4500, 4500, 4500, 4500, 4500, 4500,
    4500, 4500, 4500, 4500, 4500, 4500
};

// ---------------------------------------------------------------------------
void RGB_LED_Init(void)
{
    // MCC already calls SCCP1/2/3_PWM_Initialize() in SYS_Initialize()
    // but you can call them explicitly here if needed:
    // SCCP1_PWM_Initialize();
    // SCCP2_PWM_Initialize();
    // SCCP3_PWM_Initialize();

    // Start all channels at 0% (LEDs off)
    RGB_LED_SetDutyRaw(0U, 0U, 0U);
}

// ---------------------------------------------------------------------------
void RGB_LED_SetDutyRaw(uint16_t red, uint16_t green, uint16_t blue)
{
    // Clamp to period max
    if (red   > RGB_PWM_PERIOD) red   = RGB_PWM_PERIOD;
    if (green > RGB_PWM_PERIOD) green = RGB_PWM_PERIOD;
    if (blue  > RGB_PWM_PERIOD) blue  = RGB_PWM_PERIOD;

    // In Dual Edge Buffered mode:
    //   RA = rising edge  (keep at 0 for standard PWM)
    //   RB = falling edge (= duty count)
    CCP1RA = 0U;    CCP1RB = red;    // Red   - SCCP1
    CCP2RA = 0U;    CCP2RB = green;  // Green - SCCP2
    CCP3RA = 0U;    CCP3RB = blue;   // Blue  - SCCP3

    // Values are double-buffered; they latch on next period boundary
}

// ---------------------------------------------------------------------------
void RGB_LED_SetColor(uint8_t r, uint8_t g, uint8_t b)
{
    // Linear scale: 0–255 → 0–4500
    uint16_t red   = (uint32_t)r * RGB_PWM_PERIOD / 255U;
    uint16_t green = (uint32_t)g * RGB_PWM_PERIOD / 255U;
    uint16_t blue  = (uint32_t)b * RGB_PWM_PERIOD / 255U;

    RGB_LED_SetDutyRaw(red, green, blue);
}

// ---------------------------------------------------------------------------
void RGB_LED_SetColorGamma(uint8_t r, uint8_t g, uint8_t b)
{
    RGB_LED_SetDutyRaw(gamma_table[r], gamma_table[g], gamma_table[b]);
}