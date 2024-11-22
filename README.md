1. Title of the project
Truls Smash Pong
Objective and Requirements


2. The aim of the project is to develop the classic game “pong” on the dtek5 board. Pong is a simple two-player game where each player controls a vertical paddle on opposite sides of the screen, trying to hit a ball back and forth. The ball bounces off the top and bottom edges, and the goal is to make the ball pass your opponent's paddle to earn a point. The first player to reach a set number of points wins.


Requirements:
- Display game on VGA graphical display.
- Ball moves in X and Y directions.
- Paddles move in Y direction.
- Ball bounces naturally on paddles and sides.
- Detect and display a player wins.
- Paddles controlled by switches on the board.
- Score displayed on the board 7-segment display.


3. Solution 
We will use the dtek5 board and display it on a VGA graphical display. The paddles will be controlled by the switches on the board and the 7-segment display will display the current score between the two players. The graphics will be updated at a fitting frequency by using the internal clock. We will build a collision and physic logic which will control the interactions and movement of the paddles, sides and ball. We will develop the game mostly in C but with some assembly if needed.
Verification 


4. Verification
We will test the game by testing different test cases to ensure the functionality of the game. The test cases are related to the requirements and could for instance be moving the paddle towards the end of the screen and what happens if the ball hits the side of the paddle. These edge cases are interesting to test since they might be things that aren't usually detected when doing regular testing. More of these tests will be specified when we are closer to the finished product.




5. Contributions
Filip will mainly focus on implementation of the VGA graphical display. Adam will mainly focus mainly on the game logic. However, from the lab exercises we found it very useful to work in collaboration and discuss problems, so we intend also to work closely and support each other in implementing graphics and logic. 
Reflections

6. Reflections
We will reflect on the project and our challenges and successes after and through the project development. 