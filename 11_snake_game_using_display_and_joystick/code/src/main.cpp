#include "mbed.h"
#include "C12832A1Z.h"

C12832A1Z lcd(p5, p7, p6, p8, p11);

using namespace std::chrono_literals;

// Joystick
DigitalIn joy_up(p15);
DigitalIn joy_down(p12);
DigitalIn joy_left(p13);
DigitalIn joy_right(p16);
DigitalIn joy_fire(p14);

//variables for snake game
int snake_x[100];  //snake body x positions
int snake_y[100];  //snake body y positions
int snake_length = 3; //the initial length of the snake
int food_x, food_y;
int dir_x = 1;  //direction parameters: 1=right, -1=left, 0=none
int dir_y = 0;  // direction parameters: 1=down, -1=up, 0=none
bool game_over = false;
int score = 0; //storing the scores

void init_game() {
    //starting the snake in the middle
    snake_x[0] = 64;
    snake_y[0] = 16;
    snake_x[1] = 62;
    snake_y[1] = 16;
    snake_x[2] = 60;
    snake_y[2] = 16;
    
    snake_length = 3;
    dir_x = 1;
    dir_y = 0;
    game_over = false;
    score = 0;
    
    //place first food (fixed position)
    food_x = 100;
    food_y = 20;
}

void spawn_food() {
    //random position (simple pseudo-random)
    food_x = (rand() % 120) + 4;
    food_y = (rand() % 24) + 4;
    /*
    The game border is drawn with lcd.rectangle(0, 0, 127, 31);. 
    This means the usable display area is from X=0 to X=127 (128 pixels wide) and Y=0 to Y=31 (32 pixels tall).
    */
}

void draw_game() {
    lcd.cls();
    
    //draw border
    lcd.rectangle(0, 0, 127, 31);
    
    //drawing snake
    for(int i = 0; i < snake_length; i++) {
        if(i == 0) {
            //the head will be a bigger square
            lcd.fillrect(snake_x[i]-1, snake_y[i]-1, snake_x[i]+1, snake_y[i]+1);
        } else {
            //the body will bre a single pixel
            lcd.fillrect(snake_x[i], snake_y[i], snake_x[i]+1, snake_y[i]+1);
        }
    }
    
    //drawing food
    lcd.fillcircle(food_x, food_y, 2);
    
    //shwoing scores
    lcd.locate(105, 2);
    lcd.printf("%d", score);
}

void update_game() {
    //reading the joystick value and updating the directions
    if(joy_up == 1 && dir_y == 0) {
        dir_x = 0;
        dir_y = -1;
    }
    else if(joy_down == 1 && dir_y == 0) {
        dir_x = 0;
        dir_y = 1;
    }
    else if(joy_left == 1 && dir_x == 0) {
        dir_x = -1;
        dir_y = 0;
    }
    else if(joy_right == 1 && dir_x == 0) {
        dir_x = 1;
        dir_y = 0;
    }
    
    //moving the snake body
    for(int i = snake_length - 1; i > 0; i--) {
        snake_x[i] = snake_x[i-1];
        snake_y[i] = snake_y[i-1];
    }
    
    //moving the snake head
    snake_x[0] += dir_x * 2;
    snake_y[0] += dir_y * 2;
    
    //checking for wall collision
    if(snake_x[0] <= 1 || snake_x[0] >= 126 || 
       snake_y[0] <= 1 || snake_y[0] >= 30) {
        game_over = true;
    }
    
    // Check self collision
    for(int i = 1; i < snake_length; i++) {
        if(snake_x[0] == snake_x[i] && snake_y[0] == snake_y[i]) {
            game_over = true;
        }
    }
    
    //checking for food collision
    if(abs(snake_x[0] - food_x) < 3 && abs(snake_y[0] - food_y) < 3) {
        score++;
        snake_length++;
        if(snake_length >= 100) snake_length = 100;  //the maximum length of the snake. after that it won't grow anymore
        spawn_food();
    }
}

int main() {
    lcd.cls();
    lcd.locate(30, 10);
    lcd.printf("Snake Game");
    lcd.locate(20, 20);
    lcd.printf("Press Fire to start!");
    
    // Wait for fire button
    while(joy_fire == 0) {
        ThisThread::sleep_for(100ms);
    }
    
    init_game();
    
    while(1) {
        if(!game_over) {
            update_game();
            draw_game();
            ThisThread::sleep_for(150ms);  //game speed
        } else {
            //game over screen
            lcd.cls();
            lcd.locate(30, 5);
            lcd.printf("GAME OVER!");
            lcd.locate(30, 15);
            lcd.printf("your score: %d", score);
            lcd.locate(15, 25);
            lcd.printf("Fire to restart. ");
            
            //waiting for fire to restart
            if(joy_fire == 1) {
                ThisThread::sleep_for(500ms);  //debounce delay, delay to avoid multiple restarts
                init_game();
            }
            
            ThisThread::sleep_for(100ms);
        }
    }
}