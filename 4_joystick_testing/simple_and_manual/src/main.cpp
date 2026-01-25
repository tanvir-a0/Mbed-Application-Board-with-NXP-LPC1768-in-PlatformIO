#include "mbed.h"

// BusIn joy(p15,p12,p13,p16); //up down left right signla
// DigitalIn fire(p14); //p14 is fire button, which lights all leds (the middle pressed button on joystick)
DigitalIn button15(p15); //up
DigitalIn button12(p12); //down
DigitalIn button13(p13); //left
DigitalIn button16(p16); //right
DigitalIn fire(p14); //fire button
//when button is pressed, it will give logic signal high (1)

// BusOut leds(LED1,LED2,LED3,LED4);
DigitalOut led1(LED1);
DigitalOut led2(LED2);
DigitalOut led3(LED3);
DigitalOut led4(LED4);

using namespace std::chrono_literals;

int main()
{
    // button15.mode(PullUp); //which means when not pressed, it will give logic signal high (1)
    // button12.mode(PullUp);
    // button13.mode(PullUp);
    // button16.mode(PullUp);
    // fire.mode(PullUp);
    
    while(1) {
        if (fire) {
            led1 = 1;
            led2 = 1;
            led3 = 1;
            led4 = 1;
        } else {
            led1 = button12;
            led2 = button13;
            led3 = button15;
            led4 = button16;
            //so that when no button is pressed, all leds are off (0000)
        }
        ThisThread::sleep_for(100ms);
    }
}