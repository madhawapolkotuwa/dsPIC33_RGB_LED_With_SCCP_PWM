
# dsPIC33 RGB LED With PWM

This project demonstrates how to use the dsPIC33Fxxxxx RGB LED with PWM.     
Used SCCP (PWM).

### Hardware

* dsPIC33CH512MP508 Development board
* RD5  -> Red   (SCCP1 output)
* RD7  -> Green (SCCP2 output)
* RB14 -> Blue  (SCCP3 output)

### Clock

* External Oscillator with PLL
* Set System(FOSC) Frequency to Maximum | FOSC/2 = 90MHz

>> if you don't know about SCCP (PWM) -> goto: [dsPIC33_PWM](https://github.com/madhawapolkotuwa/dsPIC33_PWM)