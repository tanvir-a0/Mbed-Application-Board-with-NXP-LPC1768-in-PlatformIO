#include "mbed.h"
#include "EthernetInterface.h"
#include "C12832A1Z.h"

C12832A1Z lcd(p5, p7, p6, p8, p11);

using namespace std::chrono_literals;

EthernetInterface eth;
DigitalOut led1(LED1);
DigitalOut led2(LED2);
DigitalOut led3(LED3);
DigitalOut led4(LED4);

int main() {
    lcd.cls();
    lcd.locate(0, 0);
    lcd.printf("Starting server...");
    
    // Connect to network
    int ret = eth.connect();
    
    if(ret != 0) {
        lcd.locate(0, 10);
        lcd.printf("Failed: %d", ret);
        while(1);
    }
    
    // Get IP address
    SocketAddress ip_addr;
    eth.get_ip_address(&ip_addr);
    const char *ip = ip_addr.get_ip_address();
    
    lcd.cls();
    lcd.locate(0, 0);
    lcd.printf("Server Ready");
    lcd.locate(0, 10);
    lcd.printf("%s:6060", ip);
    
    // Create TCP socket
    TCPSocket server;
    server.open(&eth);
    server.bind(6060);
    server.listen(5);
    server.set_timeout(100);
    
    int request_count = 0;
    
    while(1) {
        nsapi_error_t error;
        TCPSocket *client = server.accept(&error);
        
        if(client != nullptr) {
            request_count++;
            
            lcd.locate(0, 20);
            lcd.printf("Req: %d", request_count);
            
            // Set timeout for receiving
            client->set_timeout(2000);
            
            // Read HTTP request
            char buffer[512];
            memset(buffer, 0, sizeof(buffer));
            int n = client->recv(buffer, sizeof(buffer) - 1);
            
            if(n > 0) {
                buffer[n] = '\0';
                
                // Check LED commands and update
                if(strstr(buffer, "GET /led1on")) {
                    led1 = 1;
                }
                else if(strstr(buffer, "GET /led1off")) {
                    led1 = 0;
                }
                else if(strstr(buffer, "GET /led2on")) {
                    led2 = 1;
                }
                else if(strstr(buffer, "GET /led2off")) {
                    led2 = 0;
                }
                else if(strstr(buffer, "GET /led3on")) {
                    led3 = 1;
                }
                else if(strstr(buffer, "GET /led3off")) {
                    led3 = 0;
                }
                else if(strstr(buffer, "GET /led4on")) {
                    led4 = 1;
                }
                else if(strstr(buffer, "GET /led4off")) {
                    led4 = 0;
                }
                
                // Build response with current LED states
                char response[1024];
                snprintf(response, sizeof(response),
                    "HTTP/1.1 200 OK\r\n"
                    "Content-Type: text/html\r\n"
                    "Connection: close\r\n"
                    "\r\n"
                    "<html><head><title>mbed LED Control</title></head><body>"
                    "<h1>mbed LED Control</h1>"
                    "<h2>LED Status</h2>"
                    "<p>LED1: %s | LED2: %s | LED3: %s | LED4: %s</p>"
                    "<hr>"
                    "<h2>Controls</h2>"
                    "<p><a href='/led1on'>[LED1 ON]</a> <a href='/led1off'>[LED1 OFF]</a></p>"
                    "<p><a href='/led2on'>[LED2 ON]</a> <a href='/led2off'>[LED2 OFF]</a></p>"
                    "<p><a href='/led3on'>[LED3 ON]</a> <a href='/led3off'>[LED3 OFF]</a></p>"
                    "<p><a href='/led4on'>[LED4 ON]</a> <a href='/led4off'>[LED4 OFF]</a></p>"
                    "<hr><p>Requests: %d</p>"
                    "</body></html>",
                    led1.read() ? "ON" : "OFF",
                    led2.read() ? "ON" : "OFF",
                    led3.read() ? "ON" : "OFF",
                    led4.read() ? "ON" : "OFF",
                    request_count
                );
                
                client->send(response, strlen(response));
            }
            
            client->close();
            delete client;
        }
        
        // Small delay to prevent busy waiting
        ThisThread::sleep_for(10ms);
    }
}