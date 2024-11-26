#include <stdlib.h>
#include <stdio.h>

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 320

int ballx, bally;   /* position on the screen */
int ballw, ballh;   // ball width and height
int balldx, balldy; /* movement vector */

int p1x, p1y;
int p1w, p1h;

int p2x, p2y;
int p2w, p2h;

int p_vertical_speed;

void initializeGame()
{
    p1w = 10;
    p1h = 30;
    p1x = 10;
    p1y = (SCREEN_HEIGHT + p1h) / 2;

    p2w = 10;
    p2h = 30;
    p2x = SCREEN_WIDTH - p2w - 10;
    p2y = (SCREEN_HEIGHT + p2h) / 2;

    ballw = 8;
    ballh = 8;
    ballx = (SCREEN_WIDTH + ballw) / 2;
    bally = (SCREEN_HEIGHT + ballh) / 2;
}

void update()
{
}