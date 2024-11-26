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
extern void initializeGame();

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

/* Below is the function that will be called when an interrupt is triggered. */
void handle_interrupt(unsigned cause)
{

  delay(100);

  volatile unsigned short *timerstatus = (unsigned short *)0x04000020;
  volatile unsigned short *swithcontrol = (unsigned short *)0x0400001C;

  if (cause == 17)
  {
    *swithcontrol = (*swithcontrol & 0b10111) | 0b01000;

    tick(&mytime); // Ticks the clock once

    if ((mytime & 0xFFFF) == 0x0000)
    {
      hours++;
      if (hours > 99)
      {
        hours = 0;
      }
    }

    tick(&mytime); // Ticks the clock once

    if ((mytime & 0xFFFF) == 0x0000)
    {
      hours++;
      if (hours > 99)
      {
        hours = 0;
      }
    }

    int currenttime = mytime;
    for (int i = 1; i <= 4; i++)
    {
      int value = (currenttime & 0xF);
      set_displays(i, value);
      currenttime = currenttime >> 4;
    }

    set_displays(5, hours % 10);
    set_displays(6, hours / 10);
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

  *swithcontrol = (*swithcontrol & 0b10111) | 0b01000;

  enable_interrupt();
}

/* Your code goes into main as well as any needed functions. */
void set_leds(int led_mask)
{
  volatile int *leds = (int *)0x04000000;

  *leds = (led_mask & 0x3FF);
}

int timertest(void)
{
  volatile unsigned short *timerstatus = (unsigned short *)0x04000020;
  if ((*timerstatus) & 0x1)
  {
    *timerstatus = 0;
    timeoutcount++;
    return (1);
  }
  else
    return (0);
}

int main()
{
  labinit();
  volatile char *VGA = (volatile char *)0x08000000;
  for (int i = 0; i < 320 * 480; i++)
    VGA[i] = i / 320;

  unsigned int y_ofs = 0;
  volatile int *VGA_CTRL = (volatile int *)0x04000100;
  while (1)
  {
    *(VGA_CTRL + 1) = (unsigned int)(VGA + y_ofs * 320);
    *(VGA_CTRL + 0) = 0;
    y_ofs = (y_ofs + 1) % 240;
    for (int i = 0; i < 1000000; i++)
      asm volatile("nop");
  }
}
