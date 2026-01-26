#include "mbed.h"
#include "MMA7660.h"
#include "C12832_lcd.h"
#include <cstdio>

C12832_LCD lcd; 
MMA7660 MMA(p28, p27); //the pin out is set on the back of the application board
DigitalOut connectionLed(LED1);

void drawLevelFrame() {
    //draw outer rectangle
    lcd.rect(0, 0, 127, 31, 1);
    
    
    lcd.line(63, 0, 63, 31, 1);//drawing vertical center line of the level
    lcd.line(0, 15, 127, 15, 1); //drawing horizontal center line of the level
    
    lcd.circle(63, 15, 8, 1); 
    lcd.circle(63, 15, 16, 1);  
    lcd.circle(63, 15, 24, 1);  
    
 
    lcd.line(10, 2, 10, 5, 1); 
    lcd.line(117, 2, 117, 5, 1); 
    lcd.line(10, 26, 10, 29, 1); 
    lcd.line(117, 26, 117, 29, 1); 
    
    lcd.locate(20, 0);
    lcd.printf("LEVEL");
}

int main()
{
    int x=0,y=0;
    lcd.cls(); 
    
    if (MMA.testConnection())
        connectionLed = 1; 
    
   
    drawLevelFrame();
    
    while(1) {
    
        x = (x + MMA.x() * 32.0)/2.0;
        y = (y -(MMA.y() * 16.0))/2.0;

        //convert float to integer for display (multiply by 100 to show 2 decimals)
        int x_val = (int)(MMA.x() * 100);
        int y_val = (int)(MMA.y() * 100);
        
        lcd.locate(0, 20);
        lcd.printf("X:%d Y:%d", x_val, y_val);
        
        lcd.fillcircle(x+63, y+15, 3, 1); 
        thread_sleep_for(100); 
        lcd.fillcircle(x+63, y+15, 3, 0); 
    }

}
