#include "mbed.h"
#include "C12832A1Z.h"
#include "Small_7.h"
void debug_print(const char* message, int line);
void debug_clear();
void debug_printf(int line, const char* format, ...);
void initial_show();


C12832A1Z lcd(p5, p7, p6, p8, p11); // MOSI, SCK, Reset, A0, CS


using namespace std::chrono_literals;


DigitalIn fire(p14); // fire button (joystick center button) connected to pin p14
PwmOut spkr(p26); // the speaker connected to pin p26

int main()
{
    initial_show();
    debug_print("press fire button to start", 0);
    while (1) {
        for (float i=2000.0; i<10000.0; i+=100) {
            spkr.period(1.0/i);
            spkr=0.5;
            ThisThread::sleep_for(100ms);
        }
        spkr=0.0;
        while(!fire) {}
    }
}



















//////////////////////////////////////////Debug functions for using display starts here/////////////////////////////////////////
void debug_print(const char* message, int line = 0) {
    lcd.locate(0, line * 10);  
    lcd.printf("%s", message);
}

void debug_clear() {
    lcd.cls();
}

void debug_printf(int line, const char* format, ...) {
    char buffer[128];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    lcd.locate(0, line * 10);
    lcd.printf("%s", buffer);
}

void initial_show(){
    debug_clear();
    debug_print("line1: Hello World!", 0);
    debug_print("line2", 1);
    debug_print("line3", 2);
    ThisThread::sleep_for(2s);
    debug_clear();
}
/////////////////////////////////////////End of debug functions//////////////////////////////////////