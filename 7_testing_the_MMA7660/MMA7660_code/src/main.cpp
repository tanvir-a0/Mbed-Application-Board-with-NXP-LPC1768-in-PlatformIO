#include "mbed.h"
#include "C12832A1Z.h"
#include "Small_7.h"

void debug_print(const char* message, int line);
void debug_clear();
void debug_printf(int line, const char* format, ...);
void initial_show();

C12832A1Z lcd(p5, p7, p6, p8, p11); // MOSI, SCK, Reset, A0, CS for the display

using namespace std::chrono_literals;

// MMA7660 I2C setup
I2C i2c(p28, p27); // SDA, SCL
const int MMA7660_ADDR = 0x98; // MMA7660 I2C address (7-bit: 0x4C, 8-bit: 0x98)

//register addresses, according to the https://github.com/torvalds/linux/blob/master/drivers/iio/accel/mma7660.c
const char REG_XOUT = 0x00;
const char REG_YOUT = 0x01;
const char REG_ZOUT = 0x02;
const char REG_MODE = 0x07;

DigitalOut connectionLed(LED1);
PwmOut Zaxis_p(LED2);
PwmOut Zaxis_n(LED3);

//initialize the MMA7660
bool initMMA7660() {
    char cmd[2];
    
    //set stand
    cmd[0] = REG_MODE;
    cmd[1] = 0x00;
    if(i2c.write(MMA7660_ADDR, cmd, 2) != 0) {
        return false; // failed
    }
    
    ThisThread::sleep_for(10ms);
    
    //set to active mode
    cmd[0] = REG_MODE;
    cmd[1] = 0x01; //this is to set the MMA7660 to active mode
    if(i2c.write(MMA7660_ADDR, cmd, 2) != 0) {
        return false;
    }
    
    ThisThread::sleep_for(10ms);
    return true;
}

// Read RAW axis data
int readAxisRaw(char reg) {
    char cmd = reg;
    char data;
    
    // write register address
    i2c.write(MMA7660_ADDR, &cmd, 1, true); //repeated start
    // read data
    i2c.read(MMA7660_ADDR, &data, 1);
    
    return (int)data;
}

int main() {  
    i2c.frequency(100000); //setting the I2C frequency to 100kHz
    
    debug_clear();
    initial_show();
    debug_clear();

    debug_print("Testing MMA7660", 0);
    
    if (initMMA7660()) {
        connectionLed = 1;
        debug_print("MMA7660 OK!", 1);
    } else {
        debug_print("MMA7660 FAIL!", 1);
    }
    
    ThisThread::sleep_for(2s);
    debug_clear();
    
    int counter = 0;
    
    while(1) {
        //reading the raw values
        int raw_x = readAxisRaw(REG_XOUT);
        int raw_y = readAxisRaw(REG_YOUT);
        int raw_z = readAxisRaw(REG_ZOUT);
        
        // Display raw values
        debug_printf(0, "X:%d Y:%d", raw_x, raw_y);
        debug_printf(1, "Z:%d", raw_z);
        debug_printf(2, "Count:%d", counter);
        debug_print("LED2:+Z Axis", 3);
        
        //blinking the led when the loop is running
        connectionLed = !connectionLed;
        
        counter++;
        
        ThisThread::sleep_for(500ms);
        debug_clear();
        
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