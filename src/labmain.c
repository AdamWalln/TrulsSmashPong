/* main.c

 This file written 2024 by Artur Podobas and Pedro Antunes

 For copyright and licensing, see file COPYING */

/* Below functions are external and found in other files. */

extern void print(const char *);
extern void print_dec(unsigned int);
extern void display_string(char *);
extern void time2string(char *, int);
extern void tick(int *);
extern void delay(int);
extern void enable_interrupt(void);
extern int nextprime(int);



int mytime = 0x5957;
int hours = 49;
int timeoutcount = 0;
int prime = 1234567;
char textstring[] = "text, more text, and even more text!";

int get_display_value(int number)
{
  switch (number)
  {
  case 0:
    return 0b11000000;

  case 1:
    return 0b11111001;

  case 2:
    return 0b10100100;

  case 3:
    return 0b10110000;

  case 4:
    return 0b10011001;

  case 5:
    return 0b10010010;

  case 6:
    return 0b10000010;

  case 7:
    return 0b11111000;

  case 8:
    return 0b10000000;

  case 9:
    return 0b10010000;
  default:
    return 0;
  }
}

void set_displays(int display_number, int value)
{
  volatile int *display = (int *)(0x04000040 + (display_number * 0x10));

  int display_value = get_display_value(value);

  if (display_number == 3 || display_number == 5)
  {
    display_value -= 0b10000000;
  }

  *display = display_value;
}

int get_sw(void)
{
  volatile int *switches = (int *)0x04000010;

  return (*switches & 0x3FF);
}

int get_btn(void)
{
  volatile int *button = (int *)0x040000d0;

  return (*button & 0x1);
}



void changePadelDirection(int switches)
{
  if (switches & 0b1000000000 == 0b1000000000)
  {
      p1s = -p_vertical_speed;
  }

  if (switches & 0b1000000000 == 0b0000000000)
  {
      p1s = p_vertical_speed;
  }

  if (switches & 0b01 == 0b01)
  {
      p2s = -p_vertical_speed;
  }

  if (switches & 0b01 == 0b00)
  {
      p2s = p_vertical_speed;
  }
}


#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

int ballx, bally;   /* position on the screen */
int ballw, ballh;   // ball width and height
int balldx, balldy; /* movement vector */

int p1x, p1y;
int p1w, p1h;
int p1s;

int p2x, p2y;
int p2w, p2h;
int p2s;

int p_vertical_speed;

volatile char *VGA = (volatile char*) 0x08000000;



void initializeGame()
{
    p1w = 7;
    p1h = 30;
    p1x = 10;
    p1y = (SCREEN_HEIGHT - p1h) / 2;

    p2w = 7;
    p2h = 30;
    p2x = SCREEN_WIDTH - p2w - 10;
    p2y = (SCREEN_HEIGHT - p2h) / 2;

    ballw = 8;
    ballh = 8;
    ballx = (SCREEN_WIDTH - ballw) / 2;
    bally = (SCREEN_HEIGHT - ballh) / 2;
}

void drawRectangle(int x, int y, int w, int h, char color)
{
    for (int row = y; row < y + h; row ++){
        for (int col = x; col < x + w; col ++){
            VGA[row * SCREEN_WIDTH + col] = color;
        }
    }
}


void drawBackground()
{
  drawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 99);
}

void renderGame(){
    drawRectangle(ballx, bally, ballw, ballh, 255);
    drawRectangle(p1x, p1y, p1w, p1h, 255);
    drawRectangle(p2x, p2y, p2w, p2h, 255);
}

int check_collision()
{
    if (bally <= 15 || bally + ballh >= SCREEN_HEIGHT - 15)
    {
        balldy *= -1;
    }
    
    // if (ballx <= p1x + p1w && (bally <=)
    return 1;
}

void update()
{
  renderGame();
}





/* Below is the function that will be called when an interrupt is triggered. */
void handle_interrupt(unsigned cause)
{

  delay(100);

  volatile unsigned short *timerstatus = (unsigned short *)0x04000020;
  volatile unsigned short *swithcontrol = (unsigned short *)0x0400001C;

  if (cause == 17)
  {
    changePadelDirection(get_sw()); 
  }
  if (cause == 16)
  {
    *timerstatus = 0;

    timeoutcount++;
    if (timeoutcount == 10)
    {
      timeoutcount = 0;

      int currenttime = mytime;
      for (int i = 1; i <= 4; i++)
      {
        int value = (currenttime & 0xF);
        set_displays(i, value);
        currenttime = currenttime >> 4;
      }

      set_displays(5, hours % 10);
      set_displays(6, hours / 10);

      tick(&mytime); // Ticks the clock once

      if ((mytime & 0xFFFF) == 0x0000)
      {
        hours++;
        if (hours > 99)
        {
          hours = 0;
        }
      }
    }
  }
}

/* Add your code here for initializing interrupts. */
void labinit(void)
{
  volatile unsigned short *periodlo = (unsigned short *)0x04000028;
  volatile unsigned short *periodhi = (unsigned short *)0x0400002c;

  *periodlo = (29999999 / 60) & 0xFFFF;
  *periodhi = (29999999 / 60) >> 16; // Updating at 60 times per second (60hz)

  volatile unsigned short *timercontrol = (unsigned short *)0x04000024;

  *timercontrol = (*timercontrol & 0b1000) | 0b0111;

  volatile unsigned short *swithcontrol = (unsigned short *)0x04000018;

  *swithcontrol = (*swithcontrol & 0b0111111110) | 0b1000000001;

  enable_interrupt();
}


int main()
{
  labinit();
  initializeGame();
  drawBackground();
  
  renderGame();
  while(1)
    {
        asm volatile ("nop");
    }
}
