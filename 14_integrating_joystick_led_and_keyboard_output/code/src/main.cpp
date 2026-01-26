#include "mbed.h"
#include "USBKeyboard.h"
#include "C12832A1Z.h" // Standard LCD library for mbed App Board

//this will not work unless you connecte the other usb port (the one inbetween zigbeee pins)
//connecte that use to the device you want to control using the application board. 

//if you are using a computer make sure to have a text editior or similar open to see the result of the typing. 

C12832A1Z lcd(p5, p7, p6, p8, p11);


USBKeyboard keyboard; 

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

int main() {
    lcd.cls(); //clear the exising data
    lcd.locate(0,0); //set cursor to col 0 row 0
    lcd.printf("Macro Command Ready");
    lcd.locate(0,10);//set cursor to col 0 row 10
    lcd.printf("Press Fire to Type");

    while(1) {
        if (fire) {
            led1 = 1; led2 = 1; led3 = 1; led4 = 1; //light all leds to indicate typing
            lcd.cls();
            lcd.locate(0,0);
            lcd.printf("STATUS: TYPING...");
            
            // Execute the typing sequence
            keyboard.printf("Hello World! ");
            thread_sleep_for(500);
            
            keyboard.printf("This is mbed Application Board ");
            thread_sleep_for(500);
            
            keyboard.printf("Powered by mbed NXP LPC1768\n");
            
            lcd.locate(0,10);
            lcd.printf("STATUS: DONE!");
            thread_sleep_for(2000); 
            
            lcd.cls();
            lcd.locate(0,0);
            lcd.printf("Macro Keyboard Ready");
        } 
        
        // if fire button not pressed, use leds to indicate direction
        else {
            led1 = down;
            led2 = joy_left;
            led3 = up;
            led4 = joy_right;

            if (up) {
                lcd.locate(0,20); lcd.printf("Direction: UP   ");
            } else if (down) {
                lcd.locate(0,20); lcd.printf("Direction: DOWN ");
            } else if (joy_left) {
                lcd.locate(0,20); lcd.printf("Direction: LEFT ");
            } else if (joy_right) {
                lcd.locate(0,20); lcd.printf("Direction: RIGHT");
            } else {
                lcd.locate(0,20); lcd.printf("Direction: IDLE ");
            }
        }
        
        thread_sleep_for(50);
    }
}

