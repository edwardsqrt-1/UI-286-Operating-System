/*
 * Program: UI(286) Snake
 * Author: Edward Bierens
 * Date Created: Tuesday November 25th, 2025
 * 
 * Description: This is a simple "snake" game where you can draw a snake
 * around on the screen. W,A,S,D keys control the snake like a typical
 * video game, C changes the color of the snake, and Space pauses the game.
 * Hitting Enter will close the program and return to the CLI.
 * 
 */

#include <string.h>
#include <textmode.h>
#include <time.h>

// Possible directions that a snake may go
enum SnakeDirection {
    SNAKE_UP,
    SNAKE_DOWN,
    SNAKE_LEFT,
    SNAKE_RIGHT,
    SNAKE_STOPPED
};

// Structure for a snake
struct Snake {
    unsigned char length;
    unsigned char x;
    unsigned char y;
    unsigned char attr;
    enum SnakeDirection going;
};

// Entry point (do not modify, copy and paste this to the beginning of your program after your includes)
void main();
void __far entrypoint() {

    // Set the data segment
    __asm {
        mov ax, 0x0480
        mov ds, ax
    }

    // Call the program's main function
    main();

    // Exit back into the kernel
    return;
}

// Main program code
void main() {

    // Prepare variables
    int i = 0;
    char c = 0;
    unsigned char x,y;
    unsigned char buffer_char[40][15];
    unsigned char buffer_attr[40][15];
    struct Snake snek;
    unsigned long time_delay = 35000;

    // Initialize window
    TM_BlankScreen(BG_PURPLE);
    TM_TUIInit("\xDB SNAKE! \xDB", BG_RED | FG_MAGENTA);

    // Initialize snake
    snek.x = 0;
    snek.y = 1;
    snek.attr = 0x1B;
    snek.going = SNAKE_STOPPED;

    // Until the enter key is pressed, draw a snake on screen
    while (c != 0x18) {

        // Get the current character from the keyboard if one exists
        c = GetChar();

        // Determine whether to go 
        switch (c) {
            case 'w': // W = up
                snek.going = SNAKE_UP;
                break;
            case 'a': // A = left
                snek.going = SNAKE_LEFT;
                break;
            case 's': // S = down
                snek.going = SNAKE_DOWN;
                break;
            case 'd': // D = right
                snek.going = SNAKE_RIGHT;
                break;
            case ' ': // Space = pause

                // Show a message that it is paused
                for (y = 10; y < 15; y++) {
                    for (x = 32; x < 48; x++) {
                        buffer_char[x-32][y-10] = TM_PeekChar(x, y);
                        buffer_attr[x-32][y-10] = (TM_PeekBG(x, y) << 4) | TM_PeekFG(x,y);
                        if (x == 32 || x == 47 || y == 10 || y == 14) TM_PutChar(0xDB, x, y, BG_PURPLE | FG_WHITE);
                        else TM_PutChar(0xDB, x, y, BG_RED | FG_RED);
                    } 
                }
                TM_PutStr("Paused", 35, 12, BG_RED | FG_WHITE);

                // Wait until space is pressed again
                c = 0;
                while (c != ' ') c = GetChar();

                // Clear pause screen
                for (y = 10; y < 15; y++) for (x = 32; x < 48; x++) TM_PutChar(buffer_char[x-32][y-10], x, y, buffer_attr[x-32][y-10]);

                break;
            case 'c': // Change color
                snek.attr = (0xF0 & snek.attr) | ((snek.attr + 1) & 0x0F);
                break;
	    case ']': // Speed up snake
		time_delay -= 5000;
		break;
	    case '[': // Slow down snake
		time_delay += 5000;
		break;
	    case 'h': // Get help for the snake game
	    case '/': // Alternate help key
	    case '?': // Alternate help key
		
		// Create background box for help meny
                for (y = 6; y < 19; y++) {
                    for (x = 20; x < 60; x++) {
                        buffer_char[x-20][y-6] = TM_PeekChar(x, y);
                        buffer_attr[x-20][y-6] = (TM_PeekBG(x, y) << 4) | TM_PeekFG(x,y);
                        if (x == 20 || x == 59 || y == 6 || y == 18) TM_PutChar(0xDB, x, y, BG_PURPLE | FG_WHITE);
                        else TM_PutChar(0xDB, x, y, BG_RED | FG_RED);
                    } 
                }

		// Show help text
                TM_PutStr("Snake Help:", 35, 8, BG_RED | FG_WHITE);
		TM_PutStr("W,S,A,D - Up, Down, Left & Right", 22, 10, BG_RED | FG_WHITE);
		TM_PutStr("C - Change Snake Color", 22, 11, BG_RED | FG_WHITE);
		TM_PutStr("Spacebar - Pause/Resume", 22, 12, BG_RED | FG_WHITE);
		TM_PutStr("[ and ] - Decrease/Increase Speed", 22, 13, BG_RED | FG_WHITE);
		TM_PutStr("H or / - Display this help screen", 22, 14, BG_RED | FG_WHITE);
		TM_PutStr("Press any key to resume", 28, 16, BG_RED | FG_WHITE | CHAR_BLINK);

                // Wait until any key is pressed
                c = 0;
                while (!c) c = GetChar();

                // Clear help screen
                for (y = 6; y < 19; y++) for (x = 20; x < 60; x++) TM_PutChar(buffer_char[x-20][y-6], x, y, buffer_attr[x-20][y-6]);


		break;
        }

        // Go once in that direction
        switch (snek.going) {
            case SNAKE_UP:
                if (snek.y > 1) snek.y--;
                break;
            case SNAKE_DOWN:
                if (snek.y < TM_HEIGHT-2) snek.y++;
                break; 
            case SNAKE_LEFT:
                if (snek.x != 0) snek.x--;
                break;  
            case SNAKE_RIGHT:
                if (snek.x < TM_WIDTH-1) snek.x++;
                break;
        }

        // Show snake going in that direction
        TM_PutChar(0xDB, snek.x, snek.y, snek.attr);

        // Delay by a split-second
        Delay(time_delay);

    }

}
