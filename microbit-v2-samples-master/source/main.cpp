#include "MicroBit.h"
#include "samples/Tests.h"

MicroBit uBit;

// Set of global variables that store the state of the game, which can be modified by events from buttons, the network etc. 
// Seperate thread for drawing (infinite loop that performs a draw operation)
// Regularly do commits
// Check it works on lab machines
// Count times ball touched the paddle
// Keep comments (most)

// Set of states (ball moving (counting number of bounces on paddle), ball touches bottom(lost))
int lost = 0; // 0 -> still playing | 1 -> lost
int paddleX[] = {1, 2} ; // Current position of paddle {x, x}
int gamePause = 1001;
int ball[] = {0, 0}; // Top left pixel {x, y}
int ball_direction[] = {1, 1}; // Ball direction: {0 for left & 1 for right, 0 for upwards & 1 for downwards}. Initially direction is right downwards
// Make sure these need to be public variables or maybe just in draw_scene

int update_ball_position(int ball[], int ball_direction[], int paddleX[], int *score){
    // I don't like this many else if's but there should only be one return (at the end)
    // DONT FORGET NEED TO REMOVE PREVIOUS BALL PIXEL and INCREASE SPEED EVERY PADDLE HIT
    // Check if ball is in the 2 bottom corners between paddle and edge (like hitting a corner)
    if(ball[0] == 0 && ball[1] == 3 && paddleX[0] == 0){ // Left one
        ball_direction[0] = 1;
        ball_direction[1] = 0;
        // ball[0]++;
        // ball[1]--;
        // gamePause -= 50;
        return lost;
    } 
    else if(ball[0] == 4 && ball[1] == 3 && paddleX[1] == 4){ // Right one
        ball_direction[0] = 0;
        ball_direction[1] = 0;
        // ball[0]--;
        // ball[1]--;
        // gamePause -= 50;
        return lost;
    }
    else{
        // Check if ball direction is right downwards
            // Check if ball is on the right edge (change y)
            // Else update ball position
    
        // Check if ball direction is right upwards
            // Check if ball is on right edge (change y)
        // Check if ball is not on the right edge
        // Check if ball is not on the left edge (else if)
        // Check if ball is not on the top edge
        // Check if ball is touching the paddle
            // Check if ball is touching corner of paddle
            // Else ball is flat on the paddle (change x)

    }



    // Move ball (not else if I will have else (so that I only change ball direction above and move ball here))
    if(ball_direction[0] == 0) ball[0]--;
    else ball[0]++;

    if(ball_direction[1] == 0) ball[1]--;
    else ball[1]++;

    // Check if ball is outside (at y >= 4)
    if(ball[1] >= 4) lost = 1; 

    return lost; // 1 -> lost
}



void draw_scene(){

    // Variable for gamescore (increase by 1 for every ball movement maybe but score is param in update_ba...)
    int score = 0;

    // Inital draw of the paddle (width 2 pixels (init at 1,4))
    uBit.display.image.setPixelValue(paddleX[0], 4, 255);
    uBit.display.image.setPixelValue(paddleX[1], 4, 255);
    
    // Inital draw of the ball (init at 0,0)
    uBit.display.image.setPixelValue(ball[0], ball[1], 255);

    while(1){
        
        fiber_sleep(gamePause); // Time based on how fast the ball moves (20 paddle hits to reach max speed (-=50))
        
        // Erase previous ball pixel
        uBit.display.image.setPixelValue(ball[0], ball[1], 0);

        // Function that updates ball position and possibly direction 
        update_ball_position(ball, ball_direction, paddleX, &score);

        // Draw ball
        uBit.display.image.setPixelValue(ball[0], ball[1], 255);

        // Check if game is lost
        if(lost){// End game (maybe display sad face then score)
            uBit.display.scroll("Game Over!");
            uBit.display.scroll(score);
        }
        
        // Check if gamePause is at maximum speed (1 maybe)
        // if(gamePause > 1) // maybe in update ball funct.
        
        // If ball touches edge of paddle it goes back, if it touches top it goes to other side

        // If touched paddle, gamePause -50

    }
}

void onButtonA(MicroBitEvent e){
    // Check if paddle reached the left edge
    // if(x < 0) return;

    // Move paddle to the left, if did not reach left edge
    if(paddleX[0] > 0){
        paddleX[0]--;
        paddleX[1]--;
    }

    // Turn off LED of previous pixel
    uBit.display.image.setPixelValue(paddleX[1]+1, 4, 0);

    // Draw new paddle location
    uBit.display.image.setPixelValue(paddleX[0], 4, 255);
    uBit.display.image.setPixelValue(paddleX[1], 4, 255);
    
}

void onButtonB(MicroBitEvent e){
    // Check if paddle reached the right edge
    // if(x >= 3) return;

    // Move paddle to the right, if did not reach right edge
    if(paddleX[0] < 3){
        paddleX[0]++;
        paddleX[1]++;
    }

    // Turn off LED of previous pixel
    uBit.display.image.setPixelValue(paddleX[0]-1, 4, 0);

    // Draw new paddle location
    uBit.display.image.setPixelValue(paddleX[0], 4, 255);
    uBit.display.image.setPixelValue(paddleX[1], 4, 255);
}

int main()
{
    uBit.init();

    create_fiber(draw_scene);

    uBit.messageBus.listen(MICROBIT_ID_BUTTON_A, MICROBIT_BUTTON_EVT_CLICK, onButtonA);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_B, MICROBIT_BUTTON_EVT_CLICK, onButtonB);

    release_fiber();
}
