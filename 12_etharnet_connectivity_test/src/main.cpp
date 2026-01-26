#include "mbed.h"
#include "EthernetInterface.h"
#include "C12832A1Z.h"

C12832A1Z lcd(p5, p7, p6, p8, p11);

using namespace std::chrono_literals;

//etharnet interface
EthernetInterface eth;

//leds for status indication
DigitalOut led1(LED1);
DigitalOut led2(LED2);

int main() {
    lcd.cls();
    lcd.locate(0, 0);
    lcd.printf("Ethernet Init...");
    
    //connect to ethernet Dynamic Host Configuration Protocol (DHCP) 
    int ret = eth.connect();
    
    if (ret != 0) {
        lcd.locate(0, 10);
        lcd.printf("connection failed!");
        lcd.locate(0, 20);
        lcd.printf("error: %d", ret);
        while(1) {
            led1 = !led1;
            ThisThread::sleep_for(500ms);
        }
    }
    
    //get the ip address using SocketAddress
    SocketAddress ip_addr;
    eth.get_ip_address(&ip_addr);
    const char *ip = ip_addr.get_ip_address();
    
    lcd.cls();
    lcd.locate(0, 0);
    lcd.printf("Connected!");
    lcd.locate(0, 10);
    lcd.printf("IP:");
    lcd.locate(0, 20);
    lcd.printf("%s", ip);
    
    led2 = 1;  // Connection success
    
    ThisThread::sleep_for(5s);
    
    while(1) {
        lcd.cls();
        lcd.locate(0, 0);
        lcd.printf("ip address:");
        lcd.locate(0, 10);
        lcd.printf("%s", ip);
        lcd.locate(0, 20);
        lcd.printf("ready...");
        
        led1 = !led1;
        ThisThread::sleep_for(1s);
    }
}