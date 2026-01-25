#include "mbed.h"

DigitalOut led1(LED1);  //led 1 2 3 4 are there

int main() {
    while(1) {
        led1 = 1; //turning led 1 on
        ThisThread::sleep_for(500ms);
        led1 = 0; //turning led 1 off
        ThisThread::sleep_for(500ms);
    }
}