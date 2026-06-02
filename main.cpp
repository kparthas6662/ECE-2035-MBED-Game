//=================================================================
// The main program file.
//
// Copyright 2023 Georgia Tech. All rights reserved.
// The materials provided by the instructor in this course are for
// the use of the students currently enrolled in the course.
// Copyrighted course materials may not be further disseminated.
// This file must NOT be made publicly available anywhere.
//==================================================================


// Projet includes
#include "globals.h"
#include "hardware.h"
#include "map.h"
#include "graphics.h"
#include "speech.h"
#include <math.h>

#define CITY_HIT_MARGIN 1
#define CITY_UPPER_BOUND (SIZE_Y-(LANDSCAPE_HEIGHT+MAX_BUILDING_HEIGHT))

// Helper function declarations
void playSound(char* wav);


/////////////////////////
// Struct of Player 
/////////////////////////

/**
 * The main game state. Must include Player locations and previous locations for
 * drawing to work properly. Other items can be added as needed.
 */
struct {
    int x,y;            // Current locations
    int px, py;         // Previous locations
    bool has_key;       // flag when obtained the key
    bool game_solved;   // flag when game is complete
    bool talked_to_npc; // flag when you've talked to npc the first time
    bool enemy_one_slain; // flag for checking if initial enemy is defeated
    bool enemy_two_slain; // flag for checking if second enemy is defeated
    bool talked_second_time; // flag for checking second dialogue
    int health; // health counter
    bool controllable; // flag to check if player can be controlled

} Player;



/////////////////////////
// Get Action
/////////////////////////

/**
 * Given the game inputs, determine what kind of update needs to happen.
 * Possible return values are defined below.
 * Get Actions from User (pushbuttons, and nav_switch)
 * Based on push button and navigation switch inputs, determine which action
 * needs to be performed (may be no action).
 */
#define NO_ACTION 0
#define ACTION_BUTTON 1
#define SPECIAL_ATTACK 2
#define ATTACK_BUTTON 3
#define GO_LEFT 4
#define GO_RIGHT 5
#define GO_UP 6
#define GO_DOWN 7

int get_action(GameInputs inputs)
{
    //******************
    // TODO: Implement
    //******************
    
    // 1. Check your action and menu button inputs and return the corresponding action value
    
    // 2. Check for your navigation switch inputs and return the corresponding action value
    if (!inputs.b1) {
        return ACTION_BUTTON;
    }
    if (!inputs.b2) {
        return ATTACK_BUTTON;
    }
    if (!inputs.b3) {
        return SPECIAL_ATTACK;
    }
    if (inputs.ns_left) {
        return GO_LEFT;
    }
    if (inputs.ns_right) {
        return GO_RIGHT;
    }
    if (inputs.ns_up) {
        return GO_UP;
    }
    if (inputs.ns_down) {
        return GO_DOWN;
    }
    // If no button is pressed, just return no action value
    return NO_ACTION;
}




/////////////////////////
// Helper Functions:
/////////////////////////
// Feel free to define any helper functions here for update game





/////////////////////////
// Update Game
/////////////////////////

/**
 * Update the game state based on the user action. For example, if the user
 * requests GO_UP, then this function should determine if that is possible by
 * consulting the map, and update the Player position accordingly.
 * 
 * Return values are defined below. FULL_DRAW indicates that for this frame,
 * draw_game should not optimize drawing and should draw every tile, even if
 * the player has not moved.
 */
#define NO_RESULT 0
#define WIN_STATE 1
#define FULL_DRAW 2
#define GAME_OVER 3
int update_game(int action)
{
    
    // Save player previous location before updating
    Player.px = Player.x;
    Player.py = Player.y;
    

    //******************
    // TODO: Implement
    //******************

    
    // Do different things based on the each action.
    // You can define functions like "go_up()" that get called for each case.

    switch(action)
    {
        MapItem* m;
        case GO_UP:
            // Checks the map item in the direction the player is going
            m = get_north(Player.x, Player.y);
            // Activates condition chain if the player is controllable
            if (Player.controllable) {
                // breaks switch if the tile you're moving to isn't walkable
                if (!m->walkable) {
                break;
            }
            // change coords
            Player.y--;
            // if the tile you step on hurts you, decrement health
            if (m->type == FIRE || m->type == ENEMY_ONE || m->type == ENEMY_TWO || m->type == BOSS) {
                Player.health--;
                // once the player health falls to or below 0, go to game over screen
                if (Player.health <= 0) {
                    return GAME_OVER;
                }
            }
            }
            break;
        // same idea for other directions
        case GO_LEFT:
            m = get_west(Player.x, Player.y);
            if (Player.controllable) {
                if (!m->walkable) {
                    break;
            }
            Player.x--;
            if (m->type == FIRE || m->type == ENEMY_ONE || m->type == ENEMY_TWO || m->type == BOSS) {
                Player.health--;
                if (Player.health == 0) {
                    return GAME_OVER;
                }
            }
            }
            break;
            
        case GO_DOWN:
            if (Player.controllable) {
                m = get_south(Player.x, Player.y);
                if (!m->walkable) {
                    break;
            }
            Player.y++;
            if (m->type == FIRE || m->type == ENEMY_ONE || m->type == ENEMY_TWO || m->type == BOSS) {
                Player.health--;
                if (Player.health == 0) {
                    return GAME_OVER;
                }
            }
            }
            break;
            
        case GO_RIGHT:
            m = get_east(Player.x, Player.y);
            if (Player.controllable) {
                if (!m->walkable) {
                break;
            }
            Player.x++;
            if (m->type == FIRE || m->type == ENEMY_ONE || m->type == BOSS || m->type == ENEMY_TWO) {
                Player.health--;
                if (Player.health == 0) {
                    return GAME_OVER;
                }
            }
            }
            break;
            


        case ACTION_BUTTON:

            // Check if the player is adjacent to the NPC
            if ((get_east(Player.px, Player.py)->type == NPC) || (get_north(Player.px, Player.py)->type == NPC) ||
                (get_south(Player.px, Player.py)->type == NPC) || (get_west(Player.px, Player.py)->type == NPC)) {
                    // New event if the player has beaten the boss
                    if (Player.game_solved) {
                        const char* npc_lines[] = {"Good on you for  ",
                                                   "beating that,    ",
                                                   "take this key.   ",
                                                   "Now let me go    ",
                                                   "back to bed.     "};
                        long_speech(npc_lines, 5);
                        // Player obtains key
                        Player.has_key = true;
                        return FULL_DRAW;
                    }
                    // Checks if both enemies are defeated
                    if (Player.enemy_one_slain && Player.enemy_two_slain) {
                        const char* npc_lines[] = {"Oh, wow, you     ",
                                                   "actually won     ",
                                                   "against that?    ",
                                                   "Dang, I didn't   ",
                                                   "think this       ",
                                                   "through. Oh well,",
                                                   "take this physics",
                                                   "textbook, should ",
                                                   "work as a weapon."};
                        long_speech(npc_lines, 9);
                        Player.talked_second_time = true;
                        return FULL_DRAW;
                    }
                    if (!Player.talked_to_npc) {
                        const char* npc_lines[] = {"You want to beat ",
                                                   "Buzz? Show me    ",
                                                   "what you can do  ",
                                                   "then, buddy.     "};
                        long_speech(npc_lines, 4);
                        Player.talked_to_npc = true;
                        return FULL_DRAW;
                    }
                    // Active text that occurs if one enemy is defeated but both are not.
                    if ((Player.enemy_one_slain && !Player.enemy_two_slain) || (Player.enemy_two_slain && !Player.enemy_one_slain)) {
                        const char* npc_lines[] = {"That's good, but ",
                                                   "it's not enough! ",
                                                   "I need to see    ",
                                                   "more from you,   ",
                                                   "pal.             "};
                        long_speech(npc_lines, 5);
                        return FULL_DRAW;
                    }
                    // Generic text for if the player talks to the NPC again before beating the boss or enemy one
                    if ((Player.talked_to_npc && !Player.enemy_one_slain) || (Player.talked_second_time && !Player.game_solved)) {
                        const char* npc_lines[] = {"Well??? Get your ",
                                                   "butt into gear!!!",
                                                   "I don't get paid ",
                                                   "for you to just  ",
                                                   "sit around (do I ",
                                                   "even get paid at ",
                                                   "all, actually?)  "};
                        long_speech(npc_lines, 7);
                        return FULL_DRAW;
                    }
                    
                    
                }

            // 2. Check if near a door
            //    - if the player has the key, you win the game
            //    - if not, show speech bubbles that the play needs to get the key 
            //     -return FULL_DRAW to redraw the scene
            if ((get_east(Player.px, Player.py)->type == DOOR) || (get_north(Player.px, Player.py)->type == DOOR) ||
                (get_south(Player.px, Player.py)->type == DOOR) || (get_west(Player.px, Player.py)->type == DOOR)) {
                if (Player.has_key) {
                    return WIN_STATE;
                }
                if (!Player.game_solved) {
                    const char* lines[] = {"Did you leave the",
                                           "stove on? Might  ",
                                           "have to check in ",
                                           "the cave.        "};
                        long_speech(lines, 4);
                    return FULL_DRAW;
                }
                if (Player.game_solved) {
                    const char* lines[] = {"Might want to go ",
                                           "talk to that.....",
                                           "Thing from before"};
                        long_speech(lines, 3);
                }
                return FULL_DRAW;
            }


            // 3. Check if on Pete's cave
            //    - if the player has talked to the npc, then start the speech bubble to fight buzz
            //    - set the players coordinates for the small map
            //    - and set the map to the small map
            //     -return FULL_DRAW to redraw the scene
            if ((get_east(Player.px, Player.py)->type == CAVE) || (get_north(Player.px, Player.py)->type == CAVE) ||
                (get_south(Player.px, Player.py)->type == CAVE) || (get_west(Player.px, Player.py)->type == CAVE)) {
                if (Player.game_solved) {
                    const char* lines[] = {"You don't need to",
                                           "go there anymore."};
                        long_speech(lines, 2);
                    return FULL_DRAW;
                }
                if (Player.talked_second_time) {
                    const char* lines[] = {"Guess it's time  ",
                                           "to rumble! Get   ",
                                           "ready for a      ",
                                           "fight!           "};
                        long_speech(lines, 4);
                    Player.x = 6;
                    Player.y = 20;
                    set_active_map(1);
                    return FULL_DRAW;
                }
                if (!Player.talked_second_time) {
                    const char* lines[] = {"Doesn't look like",
                                           "there's anything ",
                                           "suspicious here. "};
                        long_speech(lines, 3);
                    return FULL_DRAW;
                }
            }

            // 4. Check if on a stairs
            //    - if so, move the player the correct coordinates
            //    - and set the map back to the main big map
            //     -return FULL_DRAW to redraw the scene
            if ((get_east(Player.px, Player.py)->type == STAIRS) || (get_north(Player.px, Player.py)->type == STAIRS) ||
                (get_south(Player.px, Player.py)->type == STAIRS) || (get_west(Player.px, Player.py)->type == STAIRS)) {
                if (Player.game_solved) {
                    Player.x = 3;
                    Player.y = 20;
                    set_active_map(0);
                    return FULL_DRAW;
                }
                    const char* lines[] = {"What are you     ",
                                           "doing? Get out   ",
                                           "there and fight! "};
                        long_speech(lines, 3);
                    return FULL_DRAW;
            }

            // Feel free to add more functions as you make the game!

    
            break;
        
        case ATTACK_BUTTON:
            // check if adjacent to enemy one. If so, do enemy slay event
            if ((get_east(Player.px, Player.py)->type == ENEMY_ONE) || (get_north(Player.px, Player.py)->type == ENEMY_ONE) ||
                (get_south(Player.px, Player.py)->type == ENEMY_ONE) || (get_west(Player.px, Player.py)->type == ENEMY_ONE)) {
                Player.enemy_one_slain = true;
                const char* lines[] = {"You obtained the ",
                                       "BLORKLE FOOT...  ",
                                       "Gross.           "};
                        long_speech(lines, 3);
                add_slain_enemy(20, 10);
                return FULL_DRAW;
            }
            // check if adjacent to enemy two. If so, do another enemy slay event
            if ((get_east(Player.px, Player.py)->type == ENEMY_TWO) || (get_north(Player.px, Player.py)->type == ENEMY_TWO) ||
                (get_south(Player.px, Player.py)->type == ENEMY_TWO) || (get_west(Player.px, Player.py)->type == ENEMY_TWO)) {
                Player.enemy_two_slain = true;
                const char* lines[] = {"You obtained the ",
                                       "BLICKLE SKULL... ",
                                       "Didn't know they ",
                                       "had those, neat. "};
                        long_speech(lines, 4);
                add_slain_enemy(20, 30);
                return FULL_DRAW;
            }
            break;
        // I'm lazy and don't want to deal with a menu, so I'm just relegating a second button for a special attack that only works on the boss.
        case SPECIAL_ATTACK:
            // series of conditionals checking that you have the permission to use the special attack
            if (!Player.talked_second_time) {
                const char* lines[] = {"You feel like    ",
                                       "there should be  ",
                                       "something in your",
                                       "hand... Maybe a  ",
                                       "textbook?        "};
                        long_speech(lines, 5);
                        add_slain_enemy(20, 10);
                return FULL_DRAW;
            }
            // if player is adjacent to the boss, do special event for defeating boss
            if ((get_east(Player.px, Player.py)->type == BOSS) || (get_north(Player.px, Player.py)->type == BOSS) ||
                (get_south(Player.px, Player.py)->type == BOSS) || (get_west(Player.px, Player.py)->type == BOSS)) {
                Player.game_solved = true;
                const char* lines[] = {"You threw the    ",
                                       "textbook at      ",
                                       "Buzz's head. He  ",
                                       "doesn't seem to  ",
                                       "understand what  ",
                                       "Gauss's Law is...",
                                       "Buzz has been    ",
                                       "slain!           ",
                                       "You pick up the  ",
                                       "SLIGHTLY DAMAGED ",
                                       "PHYSICS TEXTBOOK."};
                        long_speech(lines, 11);
                add_slain_enemy(30, 20);
                return FULL_DRAW;
            }
            else {
                const char* lines[] = {"Now's not the    ",
                                       "time for that!   "};
                long_speech(lines, 2);
                return FULL_DRAW;
            }
            break;
        //***********
        // Add more cases as needed
        //***********
    }
    
    return NO_RESULT;
}




/////////////////////////
// Draw Game
/////////////////////////

/**
 * Entry point for frame drawing. This should be called once per iteration of
 * the game loop. This draws all tiles on the screen, followed by the status 
 * bars. Unless init is nonzero, this function will optimize drawing by only 
 * drawing tiles that have changed from the previous frame.
 */
void draw_game(int init)
{
    // Draw game border first
    if(init) draw_border();
    
    // Iterate over all visible map tiles
    for (int i = -5; i <= 5; i++) // Iterate over columns of tiles
    {
        for (int j = -4; j <= 4; j++) // Iterate over one column of tiles
        {
            // Here, we have a given (i,j)
            
            // Compute the current map (x,y) of this tile
            int x = i + Player.x;
            int y = j + Player.y;
            
            // Compute the previous map (px, py) of this tile
            int px = i + Player.px;
            int py = j + Player.py;
                        
            // Compute u,v coordinates for drawing
            int u = (i+5)*11 + 3;
            int v = (j+4)*11 + 15;
            
            // Figure out what to draw
            DrawFunc draw = NULL;
//            if (init && i == 0 && j == 0) // Only draw the player on init
            if ( i == 0 && j == 0) // always draw the player
            {
                draw_player(u, v, Player.has_key);
                continue;
            }
            else if (x >= 0 && y >= 0 && x < map_width() && y < map_height()) // Current (i,j) in the map
            {
                MapItem* curr_item = get_here(x, y);
                MapItem* prev_item = get_here(px, py);
                if (init || curr_item != prev_item) // Only draw if they're different
                {
                    if (curr_item) // There's something here! Draw it
                    {
                        draw = curr_item->draw;
                    }
                    else // There used to be something, but now there isn't
                    {
                        draw = draw_nothing;
                    }
                }
                else if (curr_item && curr_item->type == CLEAR)
                {
                    // This is a special case for erasing things like doors.
                    draw = curr_item->draw; // i.e. draw_nothing
                }
            }
            else if (init) // If doing a full draw, but we're out of bounds, draw the walls.
            {
                draw = draw_wall;
            }

            // Actually draw the tile
            if (draw) draw(u, v);
        }
    }

    // Draw status bars
    draw_upper_status();
    uLCD.locate(0, 0);
    uLCD.set_font(FONT_5X7);
    uLCD.printf("X:%d Y:%d Health:%d", Player.x, Player.y, Player.health);
    draw_lower_status();
}







/////////////////////////
// Map Intialization
/////////////////////////

// Important locations for all maps
int cb_loc[2] = {5,20}; //Location of the center of the cave


/**
 * Initialize the main world map. Add walls around the edges, interior chambers,
 * and plants in the background so you can see motion.
 */
void init_main_map()
{
    //Initialize and sets current map to the first map
    Map* map = set_active_map(0);

    /////////////////////////
    //Initial Environmnet
    /////////////////////////

    //Adding random plants
    pc.printf("Adding Plants!\r\n");
    for(int i = map_width() + 3; i < map_area(); i += 39)
    {
        add_plant(i % map_width(), i / map_width());
    }

    //Adding wall borders 
    pc.printf("Adding walls!\r\n");
    add_wall(0,              0,              HORIZONTAL, map_width());
    add_wall(0,              map_height()-1, HORIZONTAL, map_width());
    add_wall(0,              0,              VERTICAL,   map_height());
    add_wall(map_width()-1,  0,              VERTICAL,   map_height());
    
    //Adding extra chamber borders 
    pc.printf("Add extra chamber\r\n");
    add_wall(30, 0, VERTICAL, 10);
    add_wall(30, 10, HORIZONTAL, 10);
    add_wall(39, 0, VERTICAL, 10);
    add_door(33, 10, HORIZONTAL, 4);

    //Adding extra cave to Buzz's evil lair
    pc.printf("Add cave\r\n");
    add_cave(cb_loc[0],cb_loc[1],1,1,5,5);      //Cave is set as a 4x4 block to be bigger
    add_cave(cb_loc[0]+1,cb_loc[1],2,1,5,5);
    add_cave(cb_loc[0],cb_loc[1]+1,3,1,5,5);
    add_cave(cb_loc[0]+1,cb_loc[1]+1,4,1,5,5);

    pc.printf("Initial environment completed\r\n");

    /////////////////////////////////
    // Characters and Items for the map
    /////////////////////////////////

    // Add NPC
    add_npc(10, 5);  //NPC is initialized to (x,y) = 10, 5. Feel free to move him around
    add_enemy_one(20, 10);
    add_enemy_two(20, 30);
    
    //***********************************
    // TODO: Implement As Needed
    //***********************************

    //Add any extra characters/items here for your project




    //Prints out map
    print_map();
}


void init_small_map()
{
    //Sets current map to the second map
    set_active_map(1);


    //***********************************
    // TODO: Implement 
    //***********************************

    // 1. Add walls to the smaller map.
    //    Set the dimensions to be 16x16  <-- you may change to your liking, but must be smaller than the main map
    //    Hint: See how walls are initialized in the main map
    pc.printf("Adding walls!\r\n");
    add_wall(0,              0,              HORIZONTAL, map_width());
    add_wall(0,              map_height()-1, HORIZONTAL, map_width());
    add_wall(0,              0,              VERTICAL,   map_height());
    add_wall(map_width()-1,  0,              VERTICAL,   map_height());
    // 2. Add a way to access your special attacks either here or in update_game() or anywhere you feel would be the best
    
    // 3. Add Boss in the map
    pc.printf("Adding boss!\r\n");
    add_buzz(30, 20);

    // You may add any extra characters/items here for your project


    // Add stairs back to main (map 0)
    add_stairs(4, 6, 0, cb_loc[0], cb_loc[1]);
    
}



/**
 * Program entry point! This is where it all begins.
 * This function orchestrates all the parts of the game. Most of your
 * implementation should be elsewhere - this holds the game loop, and should
 * read like a road map for the rest of the code.
 */
int main()
{
    // First things first: initialize hardware
    ASSERT_P(hardware_init() == ERROR_NONE, "Hardware init failed!");


    //uLCD.filled_rectangle(64, 64, 74, 74, RED); //DELETE OR COMMENT THIS LINE  <-- It is a temporary indicator that your LCD is working before you implement your code

    // Initialize the maps
    maps_init();
    init_main_map();
    init_small_map();
    
    // Initialize game state
    set_active_map(0);
    Player.x = Player.y = 5;
    Player.has_key = false;
    Player.game_solved = false;
    Player.talked_to_npc = false;
    Player.enemy_one_slain = false;
    Player.health = 2;
    Player.controllable = true;

    // Initial drawing
    draw_game(true);

    // Main game loop
    while(1)
    {

        ////////////////////////////////
        // TODO: Implement 
        ////////////////////////////////

        // Timer to measure game update speed
        Timer t; t.start();
        
        // Actually do the game update:
        // 1. Read inputs        
        GameInputs in = read_inputs();
        // 2. Determine action (get_action)       
        int action = get_action(in);
        // 3. Update game (update_game)
        int result = update_game(action);  // Set this variable "result" for the resulting state after update game

        // 3b. Check for game over based on update game result
        if (result == WIN_STATE) {
            draw_win();
            break;
        }
        if (result == GAME_OVER) {
            draw_game_over();
            break;
        }
        // 4. Draw screen to uLCD
        bool full_draw = false;
        if (result == FULL_DRAW) full_draw = true;
        draw_game(full_draw);
        
        // 5. Frame delay
        t.stop();
        int dt = t.read_ms();
        if (dt < 100) wait_ms(100 - dt);
    }


}




/////////////////////////////
//Advanced Features
/////////////////////////////

// Plays a wavfile
void playSound(char* wav)
{
    //open wav file
    FILE *wave_file;
    wave_file=fopen(wav,"r");
    
    if(wave_file != NULL) 
    {
        printf("File opened successfully\n");

        //play wav file
        printf("Sound playing...\n");
        waver.play(wave_file);
    
        //close wav file
        printf("Sound stopped...\n");
        fclose(wave_file);
        return;
    }
    
    printf("Could not open file for reading - %s\n", wav);
    return;
}
