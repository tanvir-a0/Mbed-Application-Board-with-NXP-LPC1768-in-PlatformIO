// basic mouse demonstration
// hook your USB to the lower Micro-USB slot which is inbetween the Xbee pins area
//****Warning the code will not work unless you connect to that exact usb */
#include "mbed.h"
#include "USBMouse.h"
#include "C12832A1Z.h" // Standard LCD library for mbed App Board

//mouse instances
USBMouse my_mouse;

//lcd display instance
C12832A1Z lcd(p5, p7, p6, p8, p11);

//for the joystick and fire button
DigitalIn up(p15);
DigitalIn down(p12);
DigitalIn joy_left(p13);
DigitalIn joy_right(p16);
DigitalIn fire(p14);

//leds in nxp 1768 board
DigitalOut led1(LED1);
DigitalOut led2(LED2);
DigitalOut led3(LED3);
DigitalOut led4(LED4);

int main()
{
    int16_t x = 0;
    int16_t y = 0;

    lcd.cls();
    lcd.locate(0,0);
    lcd.printf("USB Mouse Ready");
    lcd.locate(0,10);
    lcd.printf("Use Joystick");

    while (1) {
       //reset movement at the start of the loop
        x = 0;
        y = 0;

        //reading 
        if (up) {
            y = -10;
            led3 = 1;
        } else {
            led3 = 0;
        }

        if (down) {
            y = 10;
            led1 = 1;
        } else {
            led1 = 0;
        }

        if (joy_left) {
            x = -10;
            led2 = 1;
        } else {
            led2 = 0;
        }

        if (joy_right) {
            x = 10;
            led4 = 1;
        } else {
            led4 = 0;
        }

        //move the mouse only if there is some movement
        if (x != 0 || y != 0) {
            my_mouse.move(x, y);
            
            //updating the scd
            lcd.locate(0,20);
            if (up && joy_left) lcd.printf("UP-LEFT    ");
            else if (up && joy_right) lcd.printf("UP-RIGHT   ");
            else if (down && joy_left) lcd.printf("DOWN-LEFT  ");
            else if (down && joy_right) lcd.printf("DOWN-RIGHT ");
            else if (up) lcd.printf("UP         ");
            else if (down) lcd.printf("DOWN       ");
            else if (joy_left) lcd.printf("LEFT       ");
            else if (joy_right) lcd.printf("RIGHT      ");
        } else {
            lcd.locate(0,20);
            lcd.printf("IDLE       ");
        }

        //fire button to click
        if (fire) {
            my_mouse.click(MOUSE_LEFT);
            lcd.locate(0,20);
            lcd.printf("CLICK!     ");
            ThisThread::sleep_for(200);
        }

        ThisThread::sleep_for(10);
    }
}

