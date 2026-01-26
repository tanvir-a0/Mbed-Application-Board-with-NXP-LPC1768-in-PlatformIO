#include "mbed.h"
#include "C12832A1Z.h"

C12832A1Z lcd(p5, p7, p6, p8, p11);

using namespace std::chrono_literals;


AnalogIn pot1(p19); //according to the board
AnalogIn pot2(p20); //according to the board

DigitalOut statusLed(LED1);

int main() {  
    lcd.cls();
    lcd.locate(0, 0);
    lcd.printf("potentiometer Test. ");
    ThisThread::sleep_for(2s);
    
    while(1) {
        // Rread teh analogue values
        float pot1_value = pot1.read();
        float pot2_value = pot2.read();
        
        // converting to percentage
        int pot1_percent = (int)(pot1_value * 100);
        int pot2_percent = (int)(pot2_value * 100);
        
        //converting to raw values
        unsigned short pot1_raw = pot1.read_u16(); // 0 to 65535 as this is 16 bit resolution
        unsigned short pot2_raw = pot2.read_u16();
        
        lcd.cls();
        
        // showing it as  as percentage
        lcd.locate(0, 0);
        lcd.printf("Pot1: %d%%", pot1_percent);
        
        lcd.locate(0, 10);
        lcd.printf("Pot2: %d%%", pot2_percent);
        
        // Show raw values
        lcd.locate(0, 20);
        lcd.printf("Raw: %u %u", pot1_raw, pot2_raw);
        
        //statusLed = !statusLed;
        ThisThread::sleep_for(100ms);
    }
}