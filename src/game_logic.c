// #include <stdlib.h>
// #include <stdio.h>


// #define SCREEN_WIDTH 480
// #define SCREEN_HEIGHT 320

// int ballx, bally;   /* position on the screen */
// int ballw, ballh;   // ball width and height
// int balldx, balldy; /* movement vector */

// int p1x, p1y;
// int p1w, p1h;

// int p2x, p2y;
// int p2w, p2h;

// int p_vertical_speed;

// volatile char *VGA = (volatile char*) 0x08000000;

// void initializeGame()
// {
//     p1w = 10;
//     p1h = 30;
//     p1x = 10;
//     p1y = (SCREEN_HEIGHT + p1h) / 2;

//     p2w = 10;
//     p2h = 30;
//     p2x = SCREEN_WIDTH - p2w - 10;
//     p2y = (SCREEN_HEIGHT + p2h) / 2;

//     ballw = 8;
//     ballh = 8;
//     ballx = (SCREEN_WIDTH + ballw) / 2;
//     bally = (SCREEN_HEIGHT + ballh) / 2;
// }

// void drawRectangle(int x, int y, int w, int h, char color)
// {
//     for (int row = y; row > y - h; row --){
//         for (int col = x; col < x + w; col ++){
//             VGA[row * SCREEN_WIDTH + col] = color;
//         }
//     }
// }

// void renderGame(){
//     drawRectangle(ballx, bally, ballw, ballh, 255);
//     drawRectangle(p1x, p1y, p1w, p1h, 255);
//     drawRectangle(p2x, p2y, p2w, p2h, 255);
// }

// int check_collision()
// {
//     if (bally <= 15 || bally + ballh >= SCREEN_HEIGHT - 15)
//     {
//         balldy *= -1;
//     }
    
//     // if (ballx <= p1x + p1w && (bally <=)
//     return 1;
// }

// void update()
// {

//     while(1)
//     {
//         renderGame();
//         asm volatile ("nop");
//     }
// }
