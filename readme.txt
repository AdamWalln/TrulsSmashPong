Truls Smash Pong

Instructions to get started:

1. Download the neccessary programs and get the dtekv-tools files

2. Connect the dtek-v board to your computer

3. Connect the dtek-v board to a screen using the vga port

4. In the terminal compile the game by writing "make" in the src directory

5. In the dtekv-tools directory write "./dtekv-run" followed by the path to the src directory and "main.bin",
depending on your structure it might look different but here is an example "./dtekv-run ../TrulsSmashPong/src/main.bin"

6. The game will start once it is loaded onto the board and to control the padels you will use the outer switches 
(1 and 10) to control the padels.

7. If you putt the board infront of the screen with the 7-segment display away from the screen each padel will be 
controlled by the outer switch on the corresponding side and will move naturally as the switch is pointed

8. The score is displayed on the 7-segment display and the winner is decided by the player scoring 5 points first

9. The game will restart after a short pause and will keep going until the board is reloaded or powered of