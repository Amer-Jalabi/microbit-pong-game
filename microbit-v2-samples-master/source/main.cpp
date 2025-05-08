#include "MicroBit.h"
#include "samples/Tests.h"

MicroBit uBit;

// Set of global variables that store the state of the game, which can be modified by events from buttons, the network etc. 
// Seperate thread for drawing (infinite loop that performs a draw operation)
// Regularly do commits
// Check it works on lab machines
// Count times ball touched the paddle
// Keep comments (most)

// Set of states (ball moving (counting number of bounces on paddle), ball touches bottom (lost))
// CHANGE THESE TO LOCAL VARIABLES I THINK

// Current position of paddle {x, x}
int paddleX[] = {1, 2};

// Make sure these need to be public variables or maybe just in draw_scene

extern "C" int update_ball_position_assembly(int ball[], int ball_direction[], int paddleX[], int *gamePause);

int update_ball_position(int ball[], int ball_direction[], int paddleX[], int *gamePause){

    // Nothing checks if gamePause is positive or not (max speed or not but it's fine)

    // Variable to store game state. 0 -> still playing & 1 -> lost
    int lost = 0;

    // Check if ball is outside (at y >= 4)
    if(ball[1] >= 4) lost = 1; 

    // Check if ball is in the 2 bottom corners between paddle and edge (like hitting a corner)
    // Left one
    if(ball[0] == 0 && ball[1] == 3 && (paddleX[0] == 0 || paddleX[0] == 1)){
        ball_direction[0] = 1;
        ball_direction[1] = 0;
        gamePause -= 50;
    }
    // Right one
    else if(ball[0] == 4 && ball[1] == 3 && (paddleX[0] == 3 || paddleX[0] == 2)){
        ball_direction[0] = 0;
        ball_direction[1] = 0;
        gamePause -= 50;
    }
    // Check if ball is at the top right corner
    else if(ball[0] == 4 && ball[1] == 0){
        ball_direction[0] = 0;
        ball_direction[1] = 1;
    }
    // Check if ball is at the top left corner
    else if(ball[0] == 0 && ball[1] == 0){
        ball_direction[0] = 1;
        ball_direction[1] = 1;
    }
    // If not any of those special cases above then go to else
    else{

        // Check if ball direction is right & touching right wall (change x)
        if(ball_direction[0] == 1 && ball[0] == 4) ball_direction[0] = 0; 
        
        // Check if ball direction is upwards & touching top wall (change y)
        else if(ball_direction[1] == 0 && ball[1] == 0) ball_direction[1] = 1;

        // Check if ball direction is left & touching left wall (change x)
        else if(ball_direction[0] == 0 && ball[0] == 0) ball_direction[0] = 1;

        // Check if ball is touching corner of paddle (change x and y)
        // Left paddle corner: Ball is left of paddle & ball is y level above paddle & ball direction is right downwards
        else if(paddleX[0] - 1 == ball[0] && ball[1] == 3 && ball_direction[1] == 1 && ball_direction[0] == 1){
            ball_direction[0] = 0;
            ball_direction[1] = 0;
            gamePause -= 50;
        }
        // Right paddle corner: Ball is right of paddle & ball is y level above paddle & ball direction is left downwards
        else if(paddleX[1] + 1 == ball[0] && ball[1] == 3 && ball_direction[1] == 1 && ball_direction[0] == 0){
            ball_direction[0] = 1;
            ball_direction[1] = 0;
            gamePause -= 50;
        }

        // Check if ball is flat on the paddle (change y)
        // Check if ball moving right
        else if(ball_direction[0] == 1 && ball[0] + 1 == paddleX[1] && ball[1] == 3){
            ball_direction[1] = 0;
            gamePause -= 50;
        }
        
        // Else if ball is moving left
        else if(ball_direction[0] == 0 && ball[0] - 1 == paddleX[0] && ball[1] == 3){
            ball_direction[1] = 0;
            gamePause -= 50;
        }
    }

    // Move ball (change ball position)
    // If direction of ball is to the left decrease x, if it's to the right increase x.
    if(ball_direction[0] == 0) ball[0]--;
    else ball[0]++;

    // If direction of ball is upwards decrease y, if it's downwards increase y.
    if(ball_direction[1] == 0) ball[1]--;
    else ball[1]++;

    return lost;
}

void draw_scene(){

    // Top left pixel {x, y}
    int ball[] = {0, 0};
    // Ball direction: {0 for left & 1 for right, 0 for upwards & 1 for downwards}.
    int ball_direction[] = {1, 1}; // Initially direction is right downwards
    // Variable to store the game speed (the amount of time it stops between each ball pixel move(in ms))
    int gamePause = 1001;

    // Inital draw of the paddle (width 2 pixels (init at 1,4))
    uBit.display.image.setPixelValue(paddleX[0], 4, 255);
    uBit.display.image.setPixelValue(paddleX[1], 4, 255);
    
    // Inital draw of the ball (init at 0,0)
    uBit.display.image.setPixelValue(ball[0], ball[1], 255);

    while(1){

        // Time based on how fast the ball moves (20 paddle hits to reach max speed (-=50))
        fiber_sleep(gamePause);
        
        // Erase previous ball pixel
        uBit.display.image.setPixelValue(ball[0], ball[1], 0);

        // Function that updates ball position and possibly direction (update_ball_position or update_ball_position_assembly)
        int lost = update_ball_position_assembly(ball, ball_direction, paddleX, &gamePause);

        // Draw ball
        uBit.display.image.setPixelValue(ball[0], ball[1], 255);

        // Check if game is lost
        if(lost){// End game (maybe display sad face then score)
            uBit.display.scroll("Game Over! You scored: ");
            int score = (1001 - gamePause) / 50; // Smart way to calculate score from game speed variable
            uBit.display.scroll(score);
            uBit.display.scroll(" Points!");
        }
    }
}

void onButtonA(MicroBitEvent e){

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

int main(){

    // Initialize the microbit
    uBit.init();

    // Create a seperate fiber for the ball movement logic
    create_fiber(draw_scene);

    // Event handlers for moving the paddle (A(left) and B(right))
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_A, MICROBIT_BUTTON_EVT_CLICK, onButtonA);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_B, MICROBIT_BUTTON_EVT_CLICK, onButtonB);

    release_fiber();
}
