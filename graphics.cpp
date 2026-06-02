// ============================================
// The graphics class file
//
// Copyright 2023 Georgia Tech. All rights reserved.
// The materials provided by the instructor in this course are for
// the use of the students currently enrolled in the course.
// Copyrighted course materials may not be further disseminated.
// This file must NOT be made publicly available anywhere.
//==================================================================

#include "graphics.h"
#include "globals.h"



///////////////////////////////////////////
// Drawing Images based on Characters
///////////////////////////////////////////

//Additional color definitions
#define YELLOW 0xFFFF00
#define BROWN  0xD2691E
#define DIRT   BROWN
#define LBROWN 0xC4A484
// You can define more hex colors here


//Function to draw images based on characters
// - The function takes an image array and changes the color 
//   labeled by a character to a hex value (ex: 'Y' -> 0xFFF00)
void draw_img(int u, int v, const char* img)
{
    int colors[11*11];
    for (int i = 0; i < 11*11; i++)
    {
        //You can add more characters by defining their hex values above
        if (img[i] == 'R') colors[i] = RED;
        else if (img[i] == 'Y') colors[i] = YELLOW;
        else if (img[i] == 'G') colors[i] = GREEN;
        else if (img[i] == 'D') colors[i] = DIRT;
        else if (img[i] == '5') colors[i] = LGREY;
        else if (img[i] == '3') colors[i] = DGREY;
        else if (img[i] == 'L') colors[i] = LBROWN;
        else if (img[i] == 'B') colors[i] = BLUE;
        else if (img[i] == 'W') colors[i] = WHITE;
        else colors[i] = BLACK;
    }
    uLCD.BLIT(u, v, 11, 11, colors);
    wait_us(250); // Recovery time!
}


///////////////////////////////////////////
//Simple drawing of objects using uLCD methods
///////////////////////////////////////////

void draw_nothing(int u, int v)
{
    uLCD.filled_rectangle(u, v, u+10, v+10, BLACK);
}

void draw_player(int u, int v, int key)
{
    if (key)
    {
    const char* img =
        "           "
        "           "
        "   YYYYY   "
        "  YYYYYYY  "
        " YYYYYYYYY "
        "YY  YYY  YY"
        "YY  YYY  YY"
        "YYYYYYYYYYY"
        "YYYYYYYYYYY"
        "YYYYYYYYYYY"
        "YYYYYYYYYYY";
        draw_img(u, v, img);
    }
    else
    {
        const char* img =
        "           "
        "           "
        "   55555   "
        "  5555555  "
        " 555555555 "
        "55  555  55"
        "55  555  55"
        "55555555555"
        "55555555555"
        "55555555555"
        "55555555555";
        draw_img(u, v, img);
    }
}


void draw_wall(int u, int v)
{
    uLCD.filled_rectangle(u, v, u+10, v+10, BROWN);
}

void draw_door(int u, int v)
{
    draw_nothing(u,v);
    uLCD.line(u, v+6, u+11, v+6, 0xFFFF00);
}

/**
 * Draw the upper status bar.
 */
void draw_upper_status()
{
    uLCD.line(0, 9, 127, 9, BLACK);
}

/**
 * Draw the lower status bar.
 */ 
void draw_lower_status()
{
    uLCD.line(0, 118, 127, 118, BLACK);
}

/**
 * Draw the border for the map.
 */
void draw_border()
{
    uLCD.filled_rectangle(0,     9, 127,  14, WHITE); // Top
    uLCD.filled_rectangle(0,    13,   2, 114, WHITE); // Left
    uLCD.filled_rectangle(0,   114, 127, 117, WHITE); // Bottom
    uLCD.filled_rectangle(124,  14, 127, 117, WHITE); // Right
}

///////////////////////////////////////////
//Sprite drawing of objects using draw_img function
///////////////////////////////////////////

void draw_plant(int u, int v)
{
    const char* img = 
        "           "
        " GGGGGGGG  "
        " GGGGGGGGG "
        "GGGGGGGGGGG"
        "GGGGGGGGGGG"
        " GGGGGGGG  "
        "    DD     "
        "    DD     "
        "    DD     "
        "   DDDDD   "
        "  D  D  D  ";
    draw_img(u, v, img);
}


void draw_npc(int u, int v)
{
    const char* img = 
        "     R     "
        "    RRR    "
        "   RRRRR   "
        "  RRRRRRR  "
        " RRRRYRRRR "
        "RRRRYYYRRRR"
        " RRRRYRRRR "
        "  RRRRRRR  "
        "   RRRRR   "
        "    RRR    "
        "     R     ";
    draw_img(u, v, img);
}

void draw_stairs(int u, int v)
{
    const char* img =
        "        333"
        "        353"
        "      33333"
        "      35553"
        "    3333333"
        "    3555553"
        "  333333333"
        "  355555553"
        "33333333333"
        "35555555553"
        "33333333333";
    draw_img(u, v, img);
}



////////////////////////////////////////////
//Examples of Piskel sprite C array export
////////////////////////////////////////////

void draw_buzz(int u, int v)
{

int new_piskel_data[121] = {
0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff000000, 0xff000000, 0xff000000, 
0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff00fbff, 0xff000000, 0xff00fbff, 0xff000000, 0xff000000, 0xff000000, 
0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff000000, 0xff000000, 0xff000000, 
0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 
0xff000000, 0xff000000, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff000000, 
0xff000000, 0xffffffff, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 
0xffffffff, 0xff000000, 0xff000000, 0xff000000, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff000000, 
0xff000000, 0xffffffff, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 
0xff000000, 0xff000000, 0xff000000, 0xffffffff, 0xff000000, 0xffffffff, 0xff000000, 0xff00fbff, 0xff00fbff, 0xff00fbff, 0xff000000, 
0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xffffffff, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 
0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xffffffff, 0xff000000
};

   uLCD.BLIT(u,v, 11,11, new_piskel_data);
        
}


///////////////////////////////////////////
//Other sprites
///////////////////////////////////////////

void draw_cave1(int u, int v)
{
    const char* img =
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333";
    draw_img(u, v, img);
}
void draw_cave2(int u, int v)
{
    const char* img =
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333";
    draw_img(u, v, img);
}
void draw_cave3(int u, int v)
{
    const char* img =
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333000"
        "33333333000"
        "33333333000";
    draw_img(u, v, img);
}
void draw_cave4(int u, int v)
{
    const char* img =
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333"
        "33333333333";
    draw_img(u, v, img);
}


void draw_mud(int u, int v)
{
   const char* img = 
        "DDDDDDDDDDD"
        "DDD3333DD3D"
        "D33D33D33DD"
        "D3DDD33D33D"
        "DD333D333DD"
        "D33D33DDDD"
        "DDD333D333D"
        "DD3DDD3DD3D"
        "D3D333D33DD"
        "DDDDD33DDDD"
        "DDDDDDDDDDD";
    draw_img(u, v, img);
}

void draw_earth(int u, int v) {
    const char* img =
        "LLLLLLLLLLL"
        "LLDDLLLLGGL"
        "LLLDDLLGGGL"
        "LLLLLLDGGLL"
        "LLGGGLLDDDL"
        "LDDDDDLLGLL"
        "LLLLLLLGGLL"
        "LLLLLLDDLLL"
        "LLLLLLLLLDL"
        "LLLGGGDDLLL"
        "LLLLLLLLLLL";
        draw_img(u, v, img);
}

void draw_water(int u, int v) {
    const char* img =
        "BBBBBBBBBBB"
        "BBBBBBBBBBB"
        "BBBBBBBBBBB"
        "BBBBBBBBBBB"
        "BBBBBBBBBBB"
        "BBBBBBBBBBB"
        "BBBBBBBBBBB"
        "BBBBBBBBBBB"
        "BBBBBBBBBBB"
        "BBBBBBBBBBB"
        "BBBBBBBBBBB";
        draw_img(u, v, img);
}

void draw_fire(int u, int v) {
    const char* img =
        "RRRRRRRRRRR"
        "RRYYRRRRRYR"
        "RRRYYRRYRRR"
        "RRRRYYRRRYR"
        "RRYRRRRRYYR"
        "RRRYYRRRRRR"
        "RRRRRRRRRRR"
        "RRRRRRYYRRR"
        "RRRRRYRRRRR"
        "RYYYRRYYRRR"
        "RRRRRRRRRRR";
        draw_img(u, v, img);
}

void draw_enemy_one(int u, int v)
{
    const char* img = 
        "     R     "
        "  R RRR R  "
        " RRRRRRRRR "
        " RRRRRRRRR "
        " RRRRBRRRR "
        "RRRRBBBRRRR"
        " RRRRBRRRR "
        "  RRRRRRR  "
        "  RRRRRRR  "
        "  R RRR R  "
        "  R  R  R  ";
    draw_img(u, v, img);
}
void draw_enemy_two(int u, int v)
{
    const char* img = 
        "           "
        " BBBBBBBB  "
        " BBBBBBBBB "
        "BBBBBBBBBBB"
        "BBBBBBBBBBB"
        " BBBBBBBB  "
        "    WW     "
        "    WW     "
        "    WW     "
        "   WWWWW   "
        "  WWWWWWW  ";
    draw_img(u, v, img);
}
void draw_game_over() {
    uLCD.filled_rectangle(0, 0, 127, 127, BLACK);
    uLCD.locate(0, 0);
    uLCD.set_font(FONT_8X12);
    uLCD.printf("GAME OVER");
}

void draw_win() {
    uLCD.filled_rectangle(0, 0, 127, 127, BLACK);
    uLCD.locate(0, 0);
    uLCD.set_font(FONT_8X12);
    uLCD.printf("YOU WIN!");
}

