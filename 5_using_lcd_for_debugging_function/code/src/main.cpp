#include "mbed.h"
#include "C12832A1Z.h"
#include "Small_7.h"

C12832A1Z lcd(p5, p7, p6, p8, p11); // MOSI, SCK, Reset, A0, CS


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

int main() {
    initial_show();
    int counter = 0;
    while(1) {
        debug_printf(0, "counter: %d", counter);
        debug_printf(1, "counter: %d ms", counter * 100);
        
        counter++;
        ThisThread::sleep_for(100ms);
    }
}