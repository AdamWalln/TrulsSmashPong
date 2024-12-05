/* main.c

 This file written 2024 by Artur Podobas and Pedro Antunes

 For copyright and licensing, see file COPYING */

/* Below functions are external and found in other files. */

extern void print(const char *);
extern void print_dec(unsigned int);
extern void display_string(char *);
extern void delay(int);
extern void enable_interrupt(void);
extern void print_float(float);

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240
#define BACKGROUND_COLOR 98

unsigned int updateCount;
unsigned int updateTime;
unsigned int updateTotal;
unsigned int instructionCounter;
unsigned int instructionTotal;

unsigned int mhpmcounter3, mhpmcounter4, mhpmcounter5, mhpmcounter6,
    mhpmcounter7, mhpmcounter8, mhpmcounter9;
unsigned int mhpmcounter3Total, mhpmcounter4Total, mhpmcounter5Total, mhpmcounter6Total,
    mhpmcounter7Total, mhpmcounter8Total, mhpmcounter9Total;

double ballx, bally;   /* position on the screen */
int ballw, ballh;      // ball width and height
double balldx, balldy; /* movement vector */

int p1x, p1y;
int p1w, p1h;
int p1s;

int p2x, p2y;
int p2w, p2h;
int p2s;

int p_vertical_speed;
int paddle_hit_count;

int win_score = 5;
int p1score = 0;
int p2score = 0;

volatile char *VGA = (volatile char *)0x08000000;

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
  case 10: // Represents P
    return 0b10001100;
  default:
    return 0b11111111;
  }
}

void reset_counters()
{
  // Reset Counters
  //  Clear the mcycle CSR by writing 0 to it
  asm volatile("csrw mcycle, x0");

  // minstret Counts the number of instructions that have been retired.
  asm volatile("csrw minstret, x0");
  // mhpmcounter3 Counts the number of memory instructions that have been
  // retired.
  asm volatile("csrw mhpmcounter3, x0");
  // mhpmcounter4 Counts the number of times an instruction-fetch resulted in a
  // I-cache miss.
  asm volatile("csrw mhpmcounter4, x0");
  // mhpmcounter5 Counts the number of times an memory operation resulted in a
  // D-cache
  asm volatile("csrw mhpmcounter5, x0");
  // mhpmcounter6 Counts the number of stalls the CPU experienced due to I-cache
  // misses.
  asm volatile("csrw mhpmcounter6, x0");
  // mhpmcounter7 Counts the number of stalls the CPU experienced due to D-cache
  // misses.
  asm volatile("csrw mhpmcounter7, x0");
  // mhpmcounter8 Counts the number of stalls that the CPU experienced due to
  // data hazards that could not be solved by forwarding.
  asm volatile("csrw mhpmcounter8, x0");
  // mhpmcounter9 Counts the number of stalls that the CPU experienced due to
  // expensive ALU operations.
  asm volatile("csrw mhpmcounter9, x0");
}

void add_to_counters()
{
  asm("csrr %0, mcycle" : "=r"(updateTime));
  asm("csrr %0, minstret" : "=r"(instructionCounter));
  asm volatile("csrr %0, mhpmcounter3" : "=r"(mhpmcounter3));
  asm volatile("csrr %0, mhpmcounter4" : "=r"(mhpmcounter4));
  asm volatile("csrr %0, mhpmcounter5" : "=r"(mhpmcounter5));
  asm volatile("csrr %0, mhpmcounter6" : "=r"(mhpmcounter6));
  asm volatile("csrr %0, mhpmcounter7" : "=r"(mhpmcounter7));
  asm volatile("csrr %0, mhpmcounter8" : "=r"(mhpmcounter8));
  asm volatile("csrr %0,  mhpmcounter9" : "=r"(mhpmcounter9));

  // print_dec(updateTime);
  updateTotal += updateTime;
  instructionTotal += instructionCounter;
  mhpmcounter3Total += mhpmcounter3;
  mhpmcounter4Total += mhpmcounter4;
  mhpmcounter5Total += mhpmcounter5;
  mhpmcounter6Total += mhpmcounter6;
  mhpmcounter7Total += mhpmcounter7;
  mhpmcounter8Total += mhpmcounter8;
  mhpmcounter9Total += mhpmcounter9;
}

void print_counters()
{
  print("\n");
  print_dec(updateTotal); // mcycle
  print("\n");
  print_dec(instructionTotal); // minstret
  print("\n");
  print_dec(mhpmcounter3Total);
  print("\n");
  print_dec(mhpmcounter4Total);
  print("\n");
  print_dec(mhpmcounter5Total);
  print("\n");
  print_dec(mhpmcounter6Total);
  print("\n");
  print_dec(mhpmcounter7Total);
  print("\n");
  print_dec(mhpmcounter8Total);
  print("\n");
  print_dec(mhpmcounter9Total);
  print("\n");

  print("execution time (ms): ");
  print_float((float)updateTotal / (30000 * 300));
  print("\n");
  print("CPI (Cycles/Instr): ");
  print_float((float)updateTotal / instructionTotal);
  print("\n");
  print("IPC (Instr/Cycle): ");
  print_float((float)instructionTotal / updateTotal);
  print("\n");
  print("D-cache miss ratio: ");
  print_float((float)mhpmcounter5Total / mhpmcounter3Total);
  print("\n");
  print("I-cache miss ratio: ");
  print_float((float)mhpmcounter4Total / instructionTotal);
  print("\n");
  print("ALU-stall ratio: ");
  print_float((float)mhpmcounter9Total / updateTotal);
  print("\n");
  print("Hazard-stall ratio: ");
  print_float((float)mhpmcounter8Total / updateTotal);
  print("\n");
  print("Cache misses: ");
  print_float((mhpmcounter4Total + mhpmcounter5Total) / (float)(60 * 5));
  print("\n");

  updateCount = 0;
  updateTotal = 0;
  instructionCounter = 0;
  instructionTotal = 0;
  mhpmcounter3 = 0;
  mhpmcounter3Total = 0;
  mhpmcounter4 = 0;
  mhpmcounter4Total = 0;
  mhpmcounter5 = 0;
  mhpmcounter5Total = 0;
  mhpmcounter6 = 0;
  mhpmcounter6Total = 0;
  mhpmcounter7 = 0;
  mhpmcounter7Total = 0;
  mhpmcounter8 = 0;
  mhpmcounter8Total = 0;
  mhpmcounter9 = 0;
  mhpmcounter9Total = 0;
}

void set_displays(int display_number, int value)
{
  volatile int *display = (int *)(0x04000040 + (display_number * 0x10));

  int display_value = get_display_value(value);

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
  if ((switches & 0b1000000000) == 0b1000000000)
  {
    p1s = -p_vertical_speed;
  }
  else
  {
    p1s = p_vertical_speed;
  }

  if ((switches & 0b01) == 0b01)
  {
    p2s = -p_vertical_speed;
  }
  else
  {
    p2s = p_vertical_speed;
  }
}

void initializeDisplays()
{
  set_displays(1, p2score);
  set_displays(6, p1score);

  set_displays(2, -1);
  set_displays(3, -1);
  set_displays(4, -1);
  set_displays(5, -1);

  // TO DO set the other dipslays to correct values, for example to show nothing.
}

void set_ballDirection(double direction)
{
  balldx = direction;
}

void start_countdown(int time)
{
  if (time > 9)
  {
    time = 9;
  }
  add_to_counters();

  for (int i = time; i > 0; i--)
  {
    set_displays(3, i);
    delay(31000);
  }
  reset_counters();
  set_displays(3, -1);
}

void drawRectangle(int x, int y, int w, int h, char color)
{
  for (int row = y; row < y + h; row++)
  {
    for (int col = x; col < x + w; col++)
    {
      VGA[row * SCREEN_WIDTH + col] = color;
    }
  }
}

void eraseRectangle(int x, int y, int w, int h)
{
  drawRectangle(x, y, w, h, BACKGROUND_COLOR);
}

void drawBackground()
{
  drawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, BACKGROUND_COLOR);

  // draw boarders
  drawRectangle(0, 10, SCREEN_WIDTH, 5, 255);
  drawRectangle(0, SCREEN_HEIGHT - 15, SCREEN_WIDTH, 5, 255);
}

void renderGame()
{
  drawRectangle(ballx, bally, ballw, ballh, 255);
  drawRectangle(p1x, p1y, p1w, p1h, 255);
  drawRectangle(p2x, p2y, p2w, p2h, 255);
}

void eraseRendergame()
{
  eraseRectangle(ballx, bally, ballw, ballh);
  eraseRectangle(p1x, p1y, p1w, p1h);
  eraseRectangle(p2x, p2y, p2w, p2h);
}

void end_game(int player)
{

  set_displays(4, 10);
  set_displays(3, player);
  set_displays(2, -1);
  set_displays(5, -1);

  start_countdown(2);
  p1score = 0;
  p2score = 0;
}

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

  drawBackground();
  renderGame();
  initializeDisplays();

  start_countdown(3);

  // Add speed to objects and reset hit count
  p_vertical_speed = 1;
  balldy = 1;
  paddle_hit_count = 0;
  set_ballDirection(1);

  changePadelDirection(get_sw());
}

void reset_game()
{
  // Functions should place the paddles back in og positions and the ball aswell.
  initializeGame();
  // TO DO add some delay before game starts.
}

void player_scored(int player)
{
  if (player == 1)
  {
    p1score += 1;
    set_displays(6, p1score);
    set_ballDirection(2);
  }
  else if (player == 2)
  {
    p2score += 1;
    set_displays(1, p2score);
    set_ballDirection(-2);
  }

  if (p1score == win_score || p2score == win_score)
  {
    end_game(player);
  }

  reset_game();
}

void check_collision()
{

  // Collisions with paddle
  if (ballx <= p1x + p1w && (bally <= p1y + p1h && bally + ballh >= p1y))
  {
    ballx = p1x + p1w;
    balldx *= -1;
    if (p1s == -p_vertical_speed && balldy > 0)
    {
      balldy *= -1;
    }
    else if (p1s == p_vertical_speed && balldy < 0)
    {
      balldy *= -1;
    }
    paddle_hit_count += 1;
    if ((paddle_hit_count % 8) - 1 == 0)
    {
      balldx *= 1.5;
      balldy *= 1.5;
    }
  }

  if (ballx + ballw >= p2x && (bally <= p2y + p2h && bally + ballh >= p2y))
  {
    ballx = p2x - ballw;
    balldx *= -1;
    if (p2s == -p_vertical_speed && balldy > 0)
    {
      balldy *= -1;
    }
    else if (p2s == p_vertical_speed && balldy < 0)
    {
      balldy *= -1;
    }
    paddle_hit_count += 1;
    if ((paddle_hit_count % 8) - 1 == 0)
    {
      balldx *= 1.5;
      balldy *= 1.5;
    }
  }

  // Collisions with left edge, meaning p2 score
  if (ballx <= 2)
  {
    player_scored(2);
  }
  else if (ballx + ballw > SCREEN_WIDTH - 2)
  {
    player_scored(1);
  }

  if (balldx < 0)
  {
    set_displays(2, -balldx);
  }
  else
  {
    set_displays(2, balldx);
  }
  if (balldy < 0)
  {
    set_displays(5, -balldy);
  }
  else
  {
    set_displays(5, balldy);
  }
}

void move_objects()
{
  ballx += balldx;
  bally += balldy;

  if (bally <= 15)
  {
    bally = 16;
    balldy *= -1;
  }
  else if (bally + ballh >= SCREEN_HEIGHT - 15)
  {
    bally = SCREEN_HEIGHT - ballh - 15;
    balldy *= -1;
  }

  p1y += p1s;
  if (p1y <= 15)
  {
    p1y = 16;
    p1s = 0;
  }
  else if (p1y + p1h >= SCREEN_HEIGHT - 15)
  {
    p1y = SCREEN_HEIGHT - p1h - 15;
    p1s *= 0;
  }

  p2y += p2s;
  if (p2y <= 15)
  {
    p2y = 16;
    p2s = 0;
  }
  else if (p2y + p2h >= SCREEN_HEIGHT - 15)
  {
    p2y = SCREEN_HEIGHT - p2h - 15;
    p2s *= 0;
  }
}

void update()
{
  eraseRendergame();
  move_objects();
  check_collision();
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
    *swithcontrol = (*swithcontrol & 0b0111111110) | 0b1000000001;
    changePadelDirection(get_sw());
  }
  if (cause == 16)
  {
    *timerstatus = 0;

    reset_counters();
    update();
    add_to_counters();

    updateCount++;
    // print(" Update total: ");
    // print_dec(updateTotal);
    // print("\n");

    if (updateCount == 60 * 5) // Every 5 seconds an average is found
    {
      print_counters();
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

  while (1)
  {
  }
}