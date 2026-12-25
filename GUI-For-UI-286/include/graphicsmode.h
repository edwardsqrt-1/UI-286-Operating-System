#ifndef GRAPHICSMODE_H
#define GRAPHICSMODE_H
#include <charmap.h>

/* Dimensions for each of the VGA graphics modes */

// Defining the width and height of graphics mode as 640x480
#define HEIGHT 480
#define WIDTH 640

// Specify boot screen with the 320x200 mode
#define BOOT_HEIGHT 200
#define BOOT_WIDTH 320

/* Color Options for Text Mode */

// Defining foreground colors
#define C_BLACK 0x00
#define C_BLUE 0x01
#define C_GREEN 0x02
#define C_TEAL 0x03
#define C_RED 0x04
#define C_PURPLE 0x05
#define C_BROWN 0x06
#define C_LIGHTGREY 0x07
#define C_LIGHTGRAY 0x07 // Disambiguation
#define C_DARKGREY 0x08
#define C_DARKGRAY 0x08 // Disambiguation
#define C_LIGHTBLUE 0x09
#define C_LIME 0x0A
#define C_CYAN 0x0B
#define C_LIGHTRED 0x0C
#define C_MAGENTA 0x0D
#define C_YELLOW 0x0E
#define C_WHITE 0x0F

// Transparent color (two terms for it)
#define C_NONE 0xFF
#define C_TRANSPARENT 0xFF // Disambiguation

/* Functions for Graphics Mode (mainly for the 640x480 mode but some will work on 320x200) */

// Pointer to backup screen buffer
extern unsigned char __far * screen_buffer;

// Pointer to end of backup screen buffer
extern unsigned char __far * end_screen_buffer;

// Procedure to place a pixel on the screen
void GM_PutPixel(unsigned short x, unsigned short y, unsigned char c);

// Function to get a pixel color from the screen
unsigned char GM_GetPixel(unsigned short x, unsigned short y);

// Procedure to put a line on the screen
void GM_PutLine(unsigned short x_1, unsigned short y_1, unsigned short x_2, unsigned short y_2, unsigned char c);

// Procedure to put a rectangle on the screen
void GM_PutRect(unsigned short x, unsigned short y, unsigned short w, unsigned short h, unsigned char fill_color, unsigned char border_color);

// Blank out the screen to a specific color
void GM_BlankScreen(unsigned char bg);

// Procedure to print out a single character in graphics mode
void GM_PutChar(unsigned char c, unsigned short x, unsigned short y, unsigned char fg, unsigned char bg);

// Procedure to print a number in graphics mode
void GM_PutUInt(unsigned short num, unsigned short x, unsigned short y, unsigned char fg, unsigned char bg);

// Procedure to print out a string in graphics mode
void GM_PutStr(char* str, unsigned short x, unsigned short y, unsigned char fg, unsigned char bg);

#endif
