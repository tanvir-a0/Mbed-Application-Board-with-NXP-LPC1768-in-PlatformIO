#include "mbed.h"

BusIn joy(p15,p12,p13,p16); //up down left right signla
DigitalIn fire(p14); //p14 is fire button, which lights all leds (the middle pressed button on joystick)

//when button is pressed, it will give logic signal high (1)

BusOut leds(LED1,LED2,LED3,LED4);

using namespace std::chrono_literals;

int main()
{
    while(1) {
        if (fire) {
            leds=0xf;
        } else {
            leds=joy;
            //so that when no button is pressed, all leds are off (0000)
        }
        ThisThread::sleep_for(100ms);
    }
}