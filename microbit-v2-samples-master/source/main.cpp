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
int paddleX = 0; // Current position of paddle


void draw_scene(){

    int gameSpeed = 1001;
    int ballX = 0, ballY = 0; // top left pixel
 
    // Inital draw of the paddle (width 2 pixels (init at 0,4))
    uBit.display.image.setPixelValue(paddleX, 4, 255);
    uBit.display.image.setPixelValue(paddleX+1, 4, 255);
    
    // Inital draw of the ball (init at 0,0)
    uBit.display.image.setPixelValue(ballX, ballY, 255);
    while(1){
        // Check if ball is outside (at y >= 4)
        if(ballY >= 4) lost = 1; 

        // Check if game is lost
        if(lost) // End game

        // Check if gameSpeed is at maximum speed (1 maybe)
        if(gameSpeed > 1)
        
        // Maybe add direction variables (diagonally (rightUp, rightDown, leftUp, leftDown))
        uBit.display.image.setPixelValue(ballX, ballY, 255);

        fiber_sleep(gameSpeed); // Time based on how fast the ball moves (20 paddle hits to reach max speed (-=50))
    }
}

void onButtonA(MicroBitEvent e){
    // Check if paddle reached the left edge
    // if(x < 0) return;

    // Move paddle to the left, if did not reach left edge
    if(paddleX > 0) paddleX--;

    // Draw new paddle location
    uBit.display.image.setPixelValue(paddleX, 4, 255);
    uBit.display.image.setPixelValue(paddleX+1, 4, 255);
    
}

void onButtonB(MicroBitEvent e){
    // Check if paddle reached the right edge
    // if(x >= 3) return;

    // Move paddle to the right, if did not reach right edge
    if(paddleX < 3) paddleX++;

    // Draw new paddle location
    uBit.display.image.setPixelValue(paddleX, 4, 255);
    uBit.display.image.setPixelValue(paddleX+1, 4, 255);
}

int main()
{
    uBit.init();

    create_fiber(draw_scene);

    uBit.messageBus.listen(MICROBIT_ID_BUTTON_A, MICROBIT_BUTTON_EVT_CLICK, onButtonA);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_B, MICROBIT_BUTTON_EVT_CLICK, onButtonB);

    release_fiber();
}
