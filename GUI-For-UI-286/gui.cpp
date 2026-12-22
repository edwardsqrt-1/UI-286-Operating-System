/*
 * Program: Demo GUI Application for the UI(286) Operating System
 * Author: Edward Bierens
 * Date Created: Tuesday March 10th, 2026
 * 
 * Description: A testing interface for all of the UI(286) graphical functions 
 *  
 */

#include <gmodes.h>
#include <graphicsmode.h>
#include <time.h>
#include <panel.h>
#include <string.h>
#include <mouse.h>

// Externally define the cursor maps
extern unsigned char default_cursor[80];
extern unsigned char left_click_cursor[80];
extern unsigned char right_click_cursor[80];

// Entry point (do not modify, copy and paste this to the beginning of your program after your includes)
void guiroot();
void __far entrypoint() {

    // Set the data segment
    __asm {
        mov ax, 0x0480
        mov ds, ax
    }

    // Call the program's main function
    guiroot();

    // Exit back into the kernel
    return;
}

// Driver program for the GUI
void guiroot() { 

    // Initialize position and color indices to be 0
    unsigned int i = 0;
    unsigned int y = 324;
    unsigned int x = 280;
    char c, m, n;
    unsigned char color = 0;
    struct rtc_time __far* clock = (struct rtc_time __far *) 0x10000000L; // At address 0x10000

    // Initialize Panel
    Panel p(28);

    // Test widget 0 on the left
    PanelActionWidget label(0, 150, p.Height(), guiroot);
    label.SetColor(C_LIGHTGREY);
    p.AddWidget(&label);

    // Test widget 1 on the 3rd furthest from the right
    PanelActionWidget shutdown(440, 50, p.Height(), guiroot);
    shutdown.SetColor(C_RED);
    p.AddWidget(&shutdown);

    // Test widget 2 on the 2nd furthest from the right
    PanelActionWidget ret(490, 50, p.Height(), guiroot);
    ret.SetColor(C_PURPLE);
    p.AddWidget(&ret);

    // Test widget 3 on the right side of the panel
    PanelClockWidget panel_clock(540, 100, p.Height());
    panel_clock.SetColor(C_TEAL);
    p.AddWidget(&panel_clock);

    // Set the screen mode to be Mode 0x12 and point a buffer at memory
    SetGraphicsMode(MODE_640x480x16);

    // Add a cool gradient at the top
    GM_BlankScreen(C_BLUE);
    for (y = 0; y < 100; y++) {
        for (x = 0; x < 640; x++) {
            if (y < 12) GM_PutPixel(x, y, C_PURPLE);
            else if ((x + 25) % ((y - 7) / 5) == 0) GM_PutPixel(x, y, C_PURPLE);
        }
    }

    // Set title on the top of screen
    GM_PutStr("286GUI TEST BUILD...", 240, 4, C_WHITE, C_NONE);
    
    // Test number printing out
    for (int i = 0; i*3 < 100; i++) {
        GM_PutUInt(i*3, 100 + (i % 3) * 200, 120 + i * 3, C_CYAN, C_NONE);
    }

    // Test time
    GetTime(clock);
    GM_PutStr("Time the program was loaded at:", 150, 250, C_YELLOW, C_BLUE);

    /* Display the time the program was loaded */
    // Print hour
    if (clock->hour < 10) {
        GM_PutUInt(0, 408, 250, 0xF, 0x1);
        GM_PutUInt(clock->hour, 416, 250, C_WHITE, C_BLUE);
    } else GM_PutUInt(clock->hour, 408, 250, C_WHITE, C_BLUE);

    // Print the colon seperating hour and minute
    GM_PutChar(':', 424, 250, C_WHITE, C_BLUE);

    // Print the minute
    if (clock->minute < 10) {
        GM_PutUInt(0, 432, 250, C_WHITE, C_BLUE);
        GM_PutUInt(clock->minute, 440, 250, C_WHITE, C_BLUE);
    } else GM_PutUInt(clock->minute, 432, 250, C_WHITE, C_BLUE);

    // Test date
    GM_PutStr("Day the program was loaded at:", 150, 260, C_YELLOW, C_BLUE);

    /* Display the day the program was loaded */
    // Print month
    if (clock->month < 10) {
        GM_PutUInt(0, 400, 260, C_WHITE, C_BLUE);
        GM_PutUInt(clock->month, 408, 260, C_WHITE, C_BLUE);
    } else GM_PutUInt(clock->month, 400, 260, C_WHITE, C_BLUE);

    // Print the slash seperating month and day
    GM_PutChar('/', 416, 260, C_WHITE, C_BLUE);

    // Print the minute
    if (clock->day < 10) {
        GM_PutUInt(0, 424, 260, C_WHITE, C_BLUE);
        GM_PutUInt(clock->day, 432, 260, C_WHITE, C_BLUE);
    } else GM_PutUInt(clock->day, 424, 260, C_WHITE, C_BLUE);

    // Holiday easter eggs (pun not intended) :-)
    if (clock->month == 3 && clock->day == 14) GM_PutStr("Happy PI Day!", 150, 276, C_YELLOW, C_BLUE);
    if (clock->month == 12 && clock->day == 25) GM_PutStr("Merry Christmas!", 150, 276, C_LIME, C_BLUE);
    if (clock->month == 2 && clock->day == 14) GM_PutStr("Made with love!", 150, 276, C_MAGENTA, C_BLUE); 

    // Draw panel and widgets
    p.Draw();

    // Initialize the mouse and create a box for it
    Cursor cur(320, 240, default_cursor);
    m = PS2_MouseInit();
    if (m >= 0) cur.SetType(m); 
    GM_PutUInt(m, 2, 428, C_WHITE, C_BLUE);
    GM_PutRect(450, 300, 80, 80, C_GREEN, C_WHITE);
    GM_PutStr("X:", 452, 302, C_WHITE, C_GREEN);
    GM_PutStr("Y:", 452, 322, C_WHITE, C_GREEN);
    GM_PutStr("LB:", 452, 342, C_WHITE, C_GREEN);
    GM_PutStr("RB:", 452, 362, C_WHITE, C_GREEN);

    // Add a message to exit the interface
    GM_PutStr("Press X to exit this demo...", 2, 438, C_LIME, C_BLUE); 

    // Print each implemented character to the screen
    y = 324;
    x = 240;
    GM_PutStr("CHARACTER MAP:", 248, 300, C_LIGHTRED, C_BLUE);
    for (c = ' '; c <= '~'; c++) {
        
        // Go to new row
        if (((c - ' ') & 0xF) == 0 && c != ' ') {
            y += 10;
            x = 240;
        } else if (c != ' ') x += 8;

        // Print character after a delay of 0.15 seconds
        Delay(1000);
        GM_PutChar(c, x, y, C_LIME, C_BLACK);

    }

    // Wait for the Control + X key stroke, and then go back to the CLI
    c = 0;
    while (c != 'X' && c != 'x') {

        // Get character if one exists in the buffer and get time
        c = GetChar();
        panel_clock.UpdateTime();

        // Poll the mouse
        m = PS2_MousePoll(cur.AccessState());
        GM_PutStr("     ", 470, 302, C_WHITE, C_GREEN);
        GM_PutStr("     ", 470, 322, C_WHITE, C_GREEN);
        GM_PutStr("  ", 478, 342, C_WHITE, C_GREEN);
        GM_PutStr("  ", 478, 362, C_WHITE, C_GREEN);

        // Update mouse coordinates if successfully polled; place the cursor on screen
        if (m != -1) {
            GM_PutUInt(cur.AccessState()->x, 470, 302, C_WHITE, C_GREEN);
            GM_PutUInt(cur.AccessState()->y, 470, 322, C_WHITE, C_GREEN);
            GM_PutUInt(cur.AccessState()->left_clicked, 478, 342, C_WHITE, C_GREEN);
            GM_PutUInt(cur.AccessState()->right_clicked, 478, 362, C_WHITE, C_GREEN);
            if (cur.AccessState()->left_clicked) cur.ChangeIcon(left_click_cursor);
            else if (cur.AccessState()->right_clicked) cur.ChangeIcon(right_click_cursor);
            else cur.ChangeIcon(default_cursor);
            cur.PlaceCursor();
        }
    }

    // Before exiting entirely, set the graphics mode back to text
    ResetGraphicsMode();

}

// Default mouse cursor icon for the GUI
unsigned char default_cursor[80] = {
        0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0x00, 0x0E, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0x00, 0x0E, 0x0E, 0x00, 0xFF, 0xFF, 0xFF, 0xFF,
        0x00, 0x0E, 0x0E, 0x0E, 0x00, 0xFF, 0xFF, 0xFF,
        0x00, 0x0E, 0x0E, 0x0C, 0x04, 0x01, 0xFF, 0xFF,
        0x00, 0x0C, 0x0C, 0x0C, 0x0C, 0x04, 0x01, 0xFF,
        0x00, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x04, 0x01,
        0x00, 0x0C, 0x0C, 0x0C, 0x0C, 0x01, 0x01, 0xFF,
        0x00, 0x0C, 0x0C, 0x01, 0x01, 0xFF, 0xFF, 0xFF,
        0x00, 0x01, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

// Left-click mouse cursor icon for the GUI
unsigned char left_click_cursor[80] = {
        0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0x00, 0x03, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0x00, 0x03, 0x03, 0x00, 0xFF, 0xFF, 0xFF, 0xFF,
        0x00, 0x03, 0x03, 0x03, 0x00, 0xFF, 0xFF, 0xFF,
        0x00, 0x03, 0x03, 0x0C, 0x04, 0x01, 0xFF, 0xFF,
        0x00, 0x0C, 0x0C, 0x0C, 0x0C, 0x04, 0x01, 0xFF,
        0x00, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x04, 0x01,
        0x00, 0x0C, 0x0C, 0x0C, 0x0C, 0x01, 0x01, 0xFF,
        0x00, 0x0C, 0x0C, 0x01, 0x01, 0xFF, 0xFF, 0xFF,
        0x00, 0x01, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

// Right-click mouse cursor icon for the GUI
unsigned char right_click_cursor[80] = {
        0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0x00, 0x0A, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0x00, 0x0A, 0x0A, 0x00, 0xFF, 0xFF, 0xFF, 0xFF,
        0x00, 0x0A, 0x0A, 0x0A, 0x00, 0xFF, 0xFF, 0xFF,
        0x00, 0x0A, 0x0A, 0x0C, 0x04, 0x01, 0xFF, 0xFF,
        0x00, 0x0C, 0x0C, 0x0C, 0x0C, 0x04, 0x01, 0xFF,
        0x00, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x04, 0x01,
        0x00, 0x0C, 0x0C, 0x0C, 0x0C, 0x01, 0x01, 0xFF,
        0x00, 0x0C, 0x0C, 0x01, 0x01, 0xFF, 0xFF, 0xFF,
        0x00, 0x01, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};
