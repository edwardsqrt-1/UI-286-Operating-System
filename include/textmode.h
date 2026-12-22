#ifndef TEXTMODE_H
#define TEXTMODE_H

// Defining the width and height of text mode as 80x25
#define TM_HEIGHT 25
#define TM_WIDTH  80
#define TM_BYTES_PER_PIXEL 2

/* Color Options for Text Mode */
// Defining foreground colors
#define FG_BLACK 0x00
#define FG_BLUE 0x01
#define FG_GREEN 0x02
#define FG_TEAL 0x03
#define FG_RED 0x04
#define FG_PURPLE 0x05
#define FG_BROWN 0x06
#define FG_LIGHTGREY 0x07
#define FG_DARKGREY 0x08
#define FG_LIGHTBLUE 0x09
#define FG_LIME 0x0A
#define FG_CYAN 0x0B
#define FG_LIGHTRED 0x0C
#define FG_MAGENTA 0x0D
#define FG_YELLOW 0x0E
#define FG_WHITE 0x0F

// Defining background colors
#define BG_BLACK 0x00
#define BG_BLUE 0x10
#define BG_GREEN 0x20
#define BG_TEAL 0x30
#define BG_RED 0x40
#define BG_PURPLE 0x50
#define BG_BROWN 0x60
#define BG_GREY 0x70

// Defining character flash attribute
#define CHAR_FLASH 0x80
#define CHAR_BLINK 0x80 // Also aliasing to CHAR_BLINK

/* Text mode bar */
extern char bar[TM_WIDTH];

/* Text mode functions */

// Procedure to blank the screen out with a color
void TM_BlankScreen(unsigned char attr);

// Procedure to blank the screen out with a color
void TM_ClearConsole(unsigned char attr);

// Function to get current character value at character
char TM_PeekChar(unsigned char x, unsigned char y);

// Function to get background color at a character
char TM_PeekFG(unsigned char x, unsigned char y);

// Function to get foreground color at a character
char TM_PeekBG(unsigned char x, unsigned char y);

// Procedure to print out a single character
void TM_PutChar(char c, unsigned char x, unsigned char y, unsigned char attr);

// Procedure to print a number
void TM_PutUInt(unsigned short num, unsigned char x, unsigned char y, unsigned char attr);

// Procedure to clear a particular character
void TM_ClearChar(unsigned char x, unsigned char y, unsigned char attr);

// Procedure to print out a string
void TM_PutStr(char* str, unsigned char x, unsigned char y, unsigned char attr);

// Procedure to scroll the screen up by 1
void ScrollConsoleDown(char attr);

// Procedure to change the location of the text cursor
void TM_SetCursor(unsigned char x, unsigned char y);

// Initialize the text user interface
void TM_TUIInit(char* title_text, unsigned char attr);

#endif
