#include "mbed.h"
#include "C12832A1Z.h"
#include "Small_7.h"
void debug_print(const char* message, int line);
void debug_clear();
void debug_printf(int line, const char* format, ...);
void initial_show();
C12832A1Z lcd(p5, p7, p6, p8, p11); // MOSI, SCK, Reset, A0, CS for the display
using namespace std::chrono_literals;



PwmOut r (p23);
PwmOut g (p24);
PwmOut b (p25);

int main()
{
    initial_show();
    debug_clear();
    debug_print("pwm rgb start", 0);

    r.period(0.001);
    //setting the pwm period to 1ms

    while(1) {
        for(float i = 0.0; i < 1.0 ; i += 0.001) {//runs from 0 to 1 in steps of 0.001, so total 1000 steps = 1 second as period is 1ms
            float p = 3 * i; //scale to 3
            
            //when 0 < p < 1 : RED on, GREEN off, BLUE off
            //when 1 < p < 2 : RED off, GREEN on, BLUE off
            //when 2 < p < 3 : RED off, GREEN off, BLUE on

            float red_val;
            if (p < 1.0) {
                red_val = p; 
            } else if (p > 2.0) {
                red_val = 3.0 - p; 
            } else {
                red_val = 0.0; 
            }
            r = 1.0 - red_val; 

            float green_val;
            if (p < 1.0) {
                green_val = 1.0 - p; 
            } else if (p > 2.0) {
                green_val = 0.0;
            } else {
                green_val = 2.0 - p; 
            }
            g = 1.0 - green_val; 
            
            
            float blue_val;
            if (p < 1.0) {
                blue_val = 0.0; 
            } else if (p > 2.0) {
                blue_val = 3.0 - p; 
            } else {
                blue_val = p - 1.0;
            }
            b = 1.0 - blue_val; 
            
            ThisThread::sleep_for(1ms);
        }
    }
}


//////////////////////////////////////////Debug functions/////////////////////////////////////////
void debug_print(const char* message, int line) {
    lcd.locate(0, line * 8);
    lcd.printf("%-20s", message);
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
    
    lcd.locate(0, line * 8);
    lcd.printf("%-20s", buffer);
}

void initial_show(){
    debug_clear();
    debug_print("Hello World!", 0);
    debug_print("Initializing...", 1);
    ThisThread::sleep_for(2s);
    debug_clear();
}