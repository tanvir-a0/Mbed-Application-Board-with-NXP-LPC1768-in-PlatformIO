#include "mbed.h"

DigitalOut led1(LED1);  //led 1 2 3 4 are there
DigitalOut led2(LED2);
DigitalOut led3(LED3);
DigitalOut led4(LED4);

//define a delay variable
using namespace std::chrono_literals; //it is for using time literals (literals are fixed) like 500ms

auto delay = 500ms;

int delay_ms(uint32_t ms) {
    ThisThread::sleep_for(ms);
    return 0;
}
/* ThisThread:: is a namespace in Mbed OS that provides functions for controlling the current thread of execution. */

int main() {
    while(1) {
        led1 = 1; //turning led 1 on
        delay_ms(delay.count());
        led2 = 1; //turning led 2 on
        delay_ms(delay.count());
        led3 = 1; //turning led 3 on
        delay_ms(delay.count());
        led4 = 1; //turning led 4 on
        delay_ms(delay.count());
        led1 = 0; //turning led 1 off
        delay_ms(delay.count());
        led2 = 0; //turning led 2 off
        delay_ms(delay.count());
        led3 = 0; //turning led 3 off
        delay_ms(delay.count());
        led4 = 0; //turning led 4 off
        delay_ms(delay.count());
    }
}