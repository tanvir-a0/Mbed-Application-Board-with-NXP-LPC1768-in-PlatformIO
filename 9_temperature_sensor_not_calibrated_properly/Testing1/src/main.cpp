#include "mbed.h"
#include "C12832A1Z.h"
#include "Small_7.h"

C12832A1Z lcd(p5, p7, p6, p8, p11);

using namespace std::chrono_literals;

//LM75B
I2C i2c(p28, p27); // SDA=p28, SCL=p27, from Application Board schematic
const int LM75B_ADDR = 0x90;  // 0x48 << 1 = 0x90, from datasheet
const char REG_TEMP = 0x00;// from datasheet

DigitalOut statusLed(LED1);

int main() {  
    i2c.frequency(100000);
    
    lcd.cls();
    lcd.locate(0, 0);
    lcd.printf("LM75B temperature. ");
    ThisThread::sleep_for(2s);
    
    while(1) {
        char cmd = REG_TEMP;
        char data[2];
        
        i2c.write(LM75B_ADDR, &cmd, 1, true);
        i2c.read(LM75B_ADDR, data, 2);
        
        // Combine bytes: MSB contains D10-D3, LSB contains D2-D0 in bits 7-5
        int16_t temp_raw = (int16_t)((data[0] << 8) | data[1]);
        
        // Shift right by 5 to align the 11-bit value
        temp_raw = temp_raw >> 5;
        
        // Check if negative (bit 10 is sign bit for 11-bit number)
        if (temp_raw & 0x0400) {  // If bit 10 is set
            temp_raw |= 0xF800;    // Sign extend to 16-bit
        }
        
        //convert to Celsius: 0.125°C per LSB
        float temperature = temp_raw * 0.125;
        
        //split integer and decimal parts
        int temp_int = (int)temperature;
        int temp_dec = (int)((temperature - temp_int) * 100);
        if(temp_dec < 0) temp_dec = -temp_dec;
        
        lcd.cls();
        
        lcd.locate(0, 0);
        lcd.printf("Raw: %02X %02X", (unsigned char)data[0], (unsigned char)data[1]);
        
        lcd.locate(0, 10);
        lcd.printf("11bit: %d", temp_raw);
        
        lcd.locate(0, 20);
        lcd.printf("Temp: %d.%02d C", temp_int, temp_dec);
        
        statusLed = !statusLed;
        ThisThread::sleep_for(1s);
    }
}