#include "mbed.h"
#include "USBKeyboard.h"

//please make sure to connecte the secondary usb port to the pc (or thedevice you want to type to)
//the usbe in bewtern the zigbee pins

//initializing
USBKeyboard keyboard;

int main(void) {
    while (1) {
        thread_sleep_for(2000);
        keyboard.printf("Hello World! ");
        thread_sleep_for(500);
        keyboard.printf("This is mbed Application Board ");
        thread_sleep_for(500);
        keyboard.printf("Powered by mbed NXP LPC1768\n");
        thread_sleep_for(5000);
    }
}