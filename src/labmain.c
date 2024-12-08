/* labmain.c

 This file written 2024 by Filip Hjertkvist and Adam Wallén

/* Below functions are external and found in other files. */
extern void print(const char *);
extern void print_dec(unsigned int);
extern void display_string(char *);
extern void delay(int);
extern void enable_interrupt(void);
extern void print_float(float);

// Definitions for sceensize and background color
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240
#define BACKGROUND_COLOR 98

// Counters used for performence analysis
unsigned int updateCount;
unsigned int updateTime;
unsigned int updateTotal;
unsigned int instructionCounter;
unsigned int instructionTotal;

unsigned int mhpmcounter3, mhpmcounter4, mhpmcounter5, mhpmcounter6,
    mhpmcounter7, mhpmcounter8, mhpmcounter9;
unsigned int mhpmcounter3Total, mhpmcounter4Total, mhpmcounter5Total, mhpmcounter6Total,
    mhpmcounter7Total, mhpmcounter8Total, mhpmcounter9Total;

double ballx, bally;   // position on the screen
int ballw, ballh;      // ball width and height
double balldx, balldy; // movement vector

// Paddle variables
int p1x, p1y; // paddle 1 sceen position
int p1w, p1h; // paddle 1 width and height
int p1s; // paddle 1 movement direction (up or down)

// Paddle 2
int p2x, p2y;
int p2w, p2h;
int p2s;

int p_vertical_speed; // Speed for paddle 1 and 2
int paddle_hit_count; // Count hit, used for speedup of ball after x amount of hits

int win_score = 5; //Score to win
int p1score = 0;
int p2score = 0;

volatile char *VGA = (volatile char *)0x08000000; // Pointer to VGA

// Converts an integer to its corresponding 7-segment display value.
int get_display_value(int number)
{
  switch (number)
  {
  case 0: // 7-segment representation for 0
    return 0b11000000;

  case 1: // 7-segment representation for 1
    return 0b11111001;

  case 2: // 7-segment representation for 2
    return 0b10100100;

  case 3: // 7-segment representation for 3
    return 0b10110000;

  case 4: // 7-segment representation for 4
    return 0b10011001;

  case 5: // 7-segment representation for 5
    return 0b10010010;

  case 6: // 7-segment representation for 6
    return 0b10000010;

  case 7: // 7-segment representation for 7
    return 0b11111000;

  case 8: // 7-segment representation for 8
    return 0b10000000;

  case 9: // 7-segment representation for 9
    return 0b10010000;

  case 10: // 7-segment representation for 'P'
    return 0b10001100;

  default: // Default for invalid input (all segments off)
    return 0b11111111;
  }
}

void reset_counters()
{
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

// Function to read and accumulate hardware performance counters
void add_to_counters()
{
  // Read performance monitoring counters
  asm("csrr %0, mcycle" : "=r"(updateTime));
  asm("csrr %0, minstret" : "=r"(instructionCounter));
  asm volatile("csrr %0, mhpmcounter3" : "=r"(mhpmcounter3));
  asm volatile("csrr %0, mhpmcounter4" : "=r"(mhpmcounter4));
  asm volatile("csrr %0, mhpmcounter5" : "=r"(mhpmcounter5));
  asm volatile("csrr %0, mhpmcounter6" : "=r"(mhpmcounter6));
  asm volatile("csrr %0, mhpmcounter7" : "=r"(mhpmcounter7));
  asm volatile("csrr %0, mhpmcounter8" : "=r"(mhpmcounter8));
  asm volatile("csrr %0, mhpmcounter9" : "=r"(mhpmcounter9));

  // Accumulate the current counters into totals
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
  print_dec(mhpmcounter3Total); // Memory instruction counter
  print("\n");
  print_dec(mhpmcounter4Total); // I-Cache Miss
  print("\n");
  print_dec(mhpmcounter5Total); // D-Cache Miss
  print("\n");
  print_dec(mhpmcounter6Total); // I-Cache Stall
  print("\n");
  print_dec(mhpmcounter7Total); // D-Cache Stall
  print("\n");
  print_dec(mhpmcounter8Total); // Data hazard Stall
  print("\n");
  print_dec(mhpmcounter9Total); // ALU Stall
  print("\n");

  updateCount = 0; // Reset counter how many times update was called

  // Reset counters and counter totals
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

// Sets the value of a specific 7-segment display
void set_displays(int display_number, int value)
{
  // Calculate the memory-mapped address of the target display
  volatile int *display = (int *)(0x04000040 + (display_number * 0x10));

  // Get the 7-segment encoded value for the given number
  int display_value = get_display_value(value);

  // Write the encoded value to the display's memory address
  *display = display_value;
}

// Reads the current state of the switches
int get_sw(void)
{
  // Pointer to the memory-mapped register for the switches
  volatile int *switches = (int *)0x04000010;

  // Return the value of the first 10 switches (masking to 10 bits)
  return (*switches & 0x3FF);
}


void changePadelDirection(int switches)
{
  
  if ((switches & 0b1000000000) == 0b1000000000) // If the left switch is up
  {
    p1s = -p_vertical_speed;
  }
  else
  {
    p1s = p_vertical_speed;
  }

  if ((switches & 0b01) == 0b01) // If the right switch is up
  {
    p2s = -p_vertical_speed;
  }
  else
  {
    p2s = p_vertical_speed;
  }
}

// Set all 7 segment displays to the correct value before the play begin 
void initializeDisplays()
{
  //Show player scores
  set_displays(1, p2score);
  set_displays(6, p1score);

  //Display 2-5 show nothing
  set_displays(2, -1);
  set_displays(3, -1);
  set_displays(4, -1);
  set_displays(5, -1);

}

//Delays game for time amount
void start_countdown(int time, int show_display) // show_display 0 = False
{
  if (time > 9) //To avoid issues with the 7 segment displays showing incorrect values
  {
    time = 9;
  }
  add_to_counters(); //Called to save counter totals, and avoid counters being impacted by the delay

  for (int i = time; i > 0; i--) 
  {
    if (show_display != 0) //Update 7 segment display each second if show_display is true
    {
      set_displays(3, i);
    }
    delay(31000); // 1 Second
  }
  reset_counters(); //Reset the hardware counters (total counter value still keept since they are reset in print_counters())
  set_displays(3, -1); //Clear counter 7 segment display
}

// Draw and display rectange on VGA sceen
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

// Draw rectange of background color
void eraseRectangle(int x, int y, int w, int h)
{
  drawRectangle(x, y, w, h, BACKGROUND_COLOR);
}

// Draw all non-movable objects
void drawBackground()
{
  drawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, BACKGROUND_COLOR);

  // draw boarders
  drawRectangle(0, 10, SCREEN_WIDTH, 5, 255);
  drawRectangle(0, SCREEN_HEIGHT - 15, SCREEN_WIDTH, 5, 255);
}

// Draw all movable objects
void renderGame()
{
  // Ball
  drawRectangle(ballx, bally, ballw, ballh, 255);
  // Paddles
  drawRectangle(p1x, p1y, p1w, p1h, 255);
  drawRectangle(p2x, p2y, p2w, p2h, 255);
}

// Erase all movable objects
void eraseRendergame()
{
  eraseRectangle(ballx, bally, ballw, ballh);
  eraseRectangle(p1x, p1y, p1w, p1h);
  eraseRectangle(p2x, p2y, p2w, p2h);
}

// Display who won and reset the player scores
void end_game(int player)
{

  set_displays(4, 10); // "p"
  set_displays(3, player); // Player who reached win_score amount

  start_countdown(2, 0); // Short countdown before game starts
  p1score = 0;
  p2score = 0;
}

// Reset the game except for player score
void initializeGame()
{
  // Set initial positions and sizes of ball and paddles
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

  // Draw background and objects on the VGA display
  drawBackground();
  renderGame();
  // Set 7-segment displays
  initializeDisplays();

  // Start countdown and show countdown on 7 segment display
  start_countdown(3, 1);

  // Add speed to objects and reset hit count
  p_vertical_speed = 1;
  balldy = 1;
  balldx = 1;
  paddle_hit_count = 0;

  // Get the switch position and set direction of paddle
  changePadelDirection(get_sw());
}

void player_scored(int player)
{
  // Increase player score by 1
  if (player == 1)
  {
    p1score += 1;
  }
  else if (player == 2)
  {
    p2score += 1;
  }

  if (p1score == win_score || p2score == win_score)
  {
    initializeDisplays();
    end_game(player);
  }
  
  // Reset the game except for player score
  initializeGame();
}
// Checks for collisions between the ball and paddles or screen right/left edges
void check_collision()
{
  // Check collision with paddle 1 (left paddle)
  if (ballx <= p1x + p1w && (bally <= p1y + p1h && bally + ballh >= p1y))
  {
   
    ballx = p1x + p1w; // Adjust ball position to avoid overlapping with paddle
    balldx *= -1; // Reverse horizontal direction of the ball

    if (p1s == -p_vertical_speed && balldy > 0) // Reverse vertical direction if paddle is moving against ball's vertical movement
    {
      balldy *= -1;
    }
    else if (p1s == p_vertical_speed && balldy < 0)
    {
      balldy *= -1;
    }

    // Increment paddle hit count
    paddle_hit_count += 1;

    // Increase ball speed every 8 hits
    if ((paddle_hit_count % 8) - 1 == 0)
    {
      balldx *= 1.5;
      balldy *= 1.5;
    }
  }

  // Check collision with paddle 2 (right paddle)
  if (ballx + ballw >= p2x && (bally <= p2y + p2h && bally + ballh >= p2y))
  {
    ballx = p2x - ballw; // Adjust ball position to avoid overlapping with paddle
    balldx *= -1; // Reverse horizontal direction of the ball

    // Reverse vertical direction if paddle is moving against ball's vertical movement
    if (p2s == -p_vertical_speed && balldy > 0)
    {
      balldy *= -1;
    }
    else if (p2s == p_vertical_speed && balldy < 0)
    {
      balldy *= -1;
    }

    paddle_hit_count += 1; // Increment paddle hit count

    // Increase ball speed every 8 hits
    if ((paddle_hit_count % 8) - 1 == 0)
    {
      balldx *= 1.5;
      balldy *= 1.5;
    }
  }

  // Check collision with left screen edge (p2 scores a point)
  if (ballx <= 2)
  {
    player_scored(2);
  }
  // Check collision with right screen edge (p1 scores a point)
  else if (ballx + ballw > SCREEN_WIDTH - 2)
  {
    player_scored(1);
  }
}

// Updates the positions of the ball and paddles based on their velocities
void move_objects()
{
  // Update the ball's position based on its velocity
  ballx += balldx;
  bally += balldy;

  // Check for collision with the top of the screen
  if (bally <= 15)
  {
    bally = 16;       // Adjust ball position to avoid overlapping the boundary
    balldy *= -1;     // Reverse vertical direction of the ball
  }
  // Check for collision with the bottom of the screen
  else if (bally + ballh >= SCREEN_HEIGHT - 15)
  {
    bally = SCREEN_HEIGHT - ballh - 15;
    balldy *= -1;                       
  }

  // Update paddle 1's position based on its speed
  p1y += p1s;

  // Prevent paddle 1 from moving out of the top boundary
  if (p1y <= 15)
  {
    p1y = 16;
    p1s = 0;        
  }
  // Prevent paddle 1 from moving out of the bottom boundary
  else if (p1y + p1h >= SCREEN_HEIGHT - 15)
  {
    p1y = SCREEN_HEIGHT - p1h - 15;
    p1s = 0;                       
  }

  // Update paddle 2's position based on its speed
  p2y += p2s;

  // Prevent paddle 2 from moving out of the top boundary
  if (p2y <= 15)
  {
    p2y = 16;       
    p2s = 0;        
  }
  // Prevent paddle 2 from moving out of the bottom boundary
  else if (p2y + p2h >= SCREEN_HEIGHT - 15)
  {
    p2y = SCREEN_HEIGHT - p2h - 15; 
    p2s = 0;
  }
}

// Main update function to handle game logic
void update()
{
  eraseRendergame(); // Clear the previous frame
  move_objects();    // Update positions of the ball and paddles
  check_collision(); // Check for collisions between objects
  renderGame();      // Render the updated game state
}


/* Below is the function that will be called when an interrupt is triggered. */
void handle_interrupt(unsigned cause)
{
  // Add a delay to debounce and prevent multiple interrupts from a single switch flip
  delay(100);

  // Pointer to the memory-mapped timer status register
  volatile unsigned short *timerstatus = (unsigned short *)0x04000020;

  // Pointer to the memory-mapped switch control register
  volatile unsigned short *swithcontrol = (unsigned short *)0x0400001C;

  // Handle switch press interrupt (cause 17)
  if (cause == 17)
  {
    // Modify switch control register to update paddle direction
    *swithcontrol = (*swithcontrol & 0b0111111110) | 0b1000000001;

    // Change paddle direction based on switch state
    changePadelDirection(get_sw());
  }

  // Handle timer interrupt (cause 16)
  if (cause == 16)
  {
    // Clear the timer status register
    *timerstatus = 0;

    // Reset and update performance counters
    reset_counters();
    update();
    add_to_counters();

    // Increment update counter
    updateCount++;

    // Every 5 seconds (60 updates per second × 5 seconds), print counters
    if (updateCount == 60 * 5)
    {
      print_counters();
    }
  }
}

/* Function for initializing interrupts. */
void labinit(void)
{
  // Pointer to the memory-mapped timer period low and high registers
  volatile unsigned short *periodlo = (unsigned short *)0x04000028;
  volatile unsigned short *periodhi = (unsigned short *)0x0400002c;

  // Set the timer period for 60 updates per second (60 Hz)
  *periodlo = (29999999 / 60) & 0xFFFF;         // Set lower 16 bits
  *periodhi = (29999999 / 60) >> 16;           // Set upper 16 bits

  // Pointer to the memory-mapped timer control register
  volatile unsigned short *timercontrol = (unsigned short *)0x04000024;

  // Configure timer: enable interrupts and set appropriate mode
  *timercontrol = (*timercontrol & 0b1000) | 0b0111;

  // Pointer to the memory-mapped switch control register
  volatile unsigned short *swithcontrol = (unsigned short *)0x04000018;

  // Configure switch control to enable interrupt generation on switch press
  *swithcontrol = (*swithcontrol & 0b0111111110) | 0b1000000001;

  // Enable global interrupts
  enable_interrupt();
}



// Entry point of the program
int main()
{
  // Initialize the hardware and interrupt settings
  labinit();

  // Set up the game, including initial positions of the ball and paddles
  initializeGame();

  // Enter an infinite loop to keep the program running
  while (1)
  {
    // Main loop is intentionally left empty as the program
    // relies on interrupts to handle game updates and logic
  }
}