//=================================================================
// The speech class file.
//
// Copyright 2023 Georgia Tech. All rights reserved.
// The materials provided by the instructor in this course are for
// the use of the students currently enrolled in the course.
// Copyrighted course materials may not be further disseminated.
// This file must NOT be made publicly available anywhere.
//==================================================================

#include "speech.h"

#include "globals.h"
#include "graphics.h"
#include "hardware.h"

///////////////////////////////
//Static function declarations
///////////////////////////////
/**
 * Draw the speech bubble background.
 */
static void draw_speech_bubble();

/**
 * Erase the speech bubble.
 */
static void erase_speech_bubble();

/**
 * Draw a single line of the speech bubble.
 * @param line The text to display
 * @param which If TOP, the first line; if BOTTOM, the second line.
 */
#define TOP    0
#define BOTTOM 1
static void draw_speech_line(const char* line, int which);


///////////////////////////////
//Drawing function declarations
///////////////////////////////


//***
// HINT: for this function and below: Check out the ULCD demo in the docs to see what
// uLCD methods you can use to draw graphics 

//Link: https://os.mbed.com/users/4180_1/notebook/ulcd-144-g2-128-by-128-color-lcd/
//***


void draw_speech_bubble()
{
    // Draw two rectangles to create black rectangle with blue border.
    uLCD.rectangle(0, 95, 127, 115, BLUE);
    uLCD.filled_rectangle(1, 96, 126, 114, BLACK);
}

void erase_speech_bubble()
{
    // Insert a large black rectangle and redraw border.
    uLCD.filled_rectangle(0, 95, 127, 115, BLACK);
    draw_border();
}

void draw_speech_line(const char* line, int which)
{
    //1. Set the location which line of text will go the uLCD
    uLCD.locate(0, which + 12);
    //2. For each character in the text, write it to uLCD
    for (int i = 0; line[i] && i < 17; i++) 
    {
        uLCD.putc(line[i]);
        wait_ms(30); 
    }
}

void speech_bubble_wait()
{
    // keep on reading input while b1 isn't pressed (active low button)
    GameInputs input;
    do {
        input = read_inputs();
        wait_ms(30);
    }while(input.b1);
}

void speech(const char* line1, const char* line2)
{
    // draws bubble, writes line one, writes line 2, waits, erases once it is done.
    draw_speech_bubble();
    draw_speech_line(line1, TOP);
    draw_speech_line(line2, BOTTOM);
    speech_bubble_wait();
    erase_speech_bubble();
}

void long_speech(const char* lines[], int n)
{
    int length;
    // Check if length is an even or odd number. If it is odd, we cut off one line for loop
    if (n % 2 == 0) {
        length = n;
    }
    else {
        length = n - 1;
    }
    // Increment by 2 through the line array and use the speech() method
    for (int i = 0; i < length; i = i + 2) {
        speech(lines[i], lines[i + 1]);
    }
    // if the length was odd, append the last line with a blank line.
    if (length == (n - 1)) {
        speech(lines[n - 1], "");
    }
}

