#include "iGraphics.h"
#include "iSound.h"
#define MAX_ENTRIES 11
#define NAME_LEN 32
#define start_page 0
#define menu_page 1
#define game_page 2
#define about_page 3
#define leaderboard_page 4
#define game_over_page 5
#define input_name_page 6
#define no_of_dots 242
int idx=0;
int game_initialized=0;
double x_pacman = 295, y_pacman = 115;
double x_pacman_center = x_pacman + 8, y_pacman_center = y_pacman + 8;
double x_blinky = 295, y_blinky = 245;// Blinky's initial position 295,245
double x_blinky_center = x_blinky + 8, y_blinky_center = y_blinky + 8;
double x_pinky = 295, y_pinky = 210;
double x_pinky_center = x_pinky + 8, y_pinky_center = y_pinky + 8;
double x_inky = 275, y_inky = 210;
double x_inky_center = x_inky + 8, y_inky_center = y_inky + 8;
double x_clayde = 315, y_clayde = 210;
double x_clayde_center = x_clayde + 8, y_clayde_center = y_clayde + 8;
int page_number = 0, channel_0, channel_1, text_movement = 0, c = 0;
int pacman_velocity = 2, ghost_velocity = 2;
int pacman_lives = 3, pacman_score = 0;
bool is_game_over = false, is_game_won = false;
bool is_sound_on = true;
int game_over_counter = 0;
bool is_mouse_on_about_button = false, is_mouse_on_leaderboard_button = false, is_mouse_on_play_button = false;
int is_frightened_mode = 0, is_healing_mode = 0, is_afraid_mode = 0;
int eaten_dot_count = 0;
int is_blinky_eaten=0 , is_pinky_eaten=0, is_inky_eaten=0, is_clayde_eaten=0;
int is_pacman_moving_left = 0, is_pacman_moving_right = 0, is_pacman_moving_up = 0, is_pacman_moving_down = 0;
int is_blinky_moving_left = 0, is_blinky_moving_right = 1, is_blinky_moving_up = 0, is_blinky_moving_down = 0;
int is_pinky_moving_left = 0, is_pinky_moving_right = 0, is_pinky_moving_up = 1, is_pinky_moving_down = 0;
int is_inky_moving_left = 0, is_inky_moving_right = 1, is_inky_moving_up = 0, is_inky_moving_down = 0;
int is_clayde_moving_left = 1, is_clayde_moving_right = 0, is_clayde_moving_up = 0, is_clayde_moving_down = 0;
char pacman_right[4][100], pacman_left[4][100], pacman_up[4][100], pacman_down[4][100];
char pacman_dying_right[11][100], pacman_dying_left[11][100], pacman_dying_up[11][100], pacman_dying_down[11][100];
char blinky_right[2][100], blinky_left[2][100], blinky_up[2][100], blinky_down[2][100];
char pinky_right[2][100], pinky_left[2][100], pinky_up[2][100], pinky_down[2][100];
char inky_right[2][100], inky_left[2][100], inky_up[2][100], inky_down[2][100];
char clayde_right[2][100], clayde_left[2][100], clayde_up[2][100], clayde_down[2][100];
char ghost_dead_left[100] ,ghost_dead_right[100], ghost_dead_up[100], ghost_dead_down[100];
char ghost_afraid[2][100],ghost_healing[4][100];
char game_loading[4][100];
char maze[3][100];
char gem_images[10][100];
char gems_images[10][100];
const char *pacman_image = "pac_asset/right/tile002.png";
const char *blinky_image = "pac_asset/blinky/right/tile002.png";
const char *pinky_image = "pac_asset/pinky/down/tile002.png";
const char *inky_image = "pac_asset/inky/up/tile002.png";
const char *clayde_image = "pac_asset/clayde/up/tile002.png";
int level = 1;
int  pacman_left_index = 0, pacman_right_index = 0, pacman_up_index = 0, pacman_down_index = 0;
int  blinky_left_index = 0, blinky_right_index = 0, blinky_up_index = 0, blinky_down_index = 0;
int  pinky_left_index = 0, pinky_right_index = 0, pinky_up_index = 0, pinky_down_index = 0;
int  inky_left_index = 0, inky_right_index = 0, inky_up_index = 0, inky_down_index = 0;
int  clayde_left_index = 0, clayde_right_index = 0, clayde_up_index = 0, clayde_down_index = 0;
int nearest_dot_forward_idx=0, blink_idx= 0;
int load_idx=0,x_pacman_loading=250,y_pacman_loading=219;
int load_counter = 0;
double x_target_blinky = 463, x_target_pinky = 170, x_target_inky = 165, x_target_clayde = 433;
double y_target_blinky = 389, y_target_pinky = 389, y_target_inky = 34, y_target_clayde = 34;
// Add these at the top (global scope)
bool is_pacman_dying = false;
int pacman_dying_frame = 0;
int chase_mode_cnt = 0;
const char* pacman_dying_direction = nullptr;
int boro_bichi = 4;
int highscore = 0;
int time_counter = 0,is_scatter_mode=1, is_chase_mode=0, scatter_mode_counter = 0, chase_mode_counter = 0;
int frightened_mode_counter = 0;
int healing_idx = 0, afraid_idx = 0;
int inky_released = 0;
int clayde_released = 0;
bool is_mouse_on_pacman = false, is_mouse_on_blinky = false, is_mouse_on_pinky = false, is_mouse_on_inky = false, is_mouse_on_clayde = false;
char leaderboard_names[MAX_ENTRIES][NAME_LEN];
int leaderboard_scores[MAX_ENTRIES];
int leaderboard_count = 0;
int max_score = 0, min_score = 999999;
char player_name[32];
int special_point_count = 0;
int random_index = 0;
int scatter_mode_duration=7;
double center_x[] = {
    //right up right
    385,395.5,406,416.5,427,437.5,437.5,437.5,437.5,437.5,437.5,437.5,437.5,437.5,427,416.5,406,395.5,
    395.5,406,416.5,427,
    //right up left
    374.5, 364, 353.5, 343, 332.5, 322, 322, 322, 322, 322,332.5, 343,353.5,364,374.5,
    311.5, 301, 
    //left up right
    224.5,235, 246, 256.5, 267, 278.5, 290, 290, 290, 290,290, 280, 269.5, 259, 249.5, 238, 
    //left up left
    217, 206.5, 195, 183.5, 172, 172, 172, 172, 172, 172, 172,217, 206.5, 195, 183.5,
    217, 206.5, 195, 183.5, 172,
    //L
    249.5,249.5,249.5,259,269.5,280,
    353.5,353.5,353.5,342,330.5,319.5,
    //taqi
    385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385, 385,
    385, 385, 385, 385, 385, 395.5, 406, 416.5, 416.5, 416.5, 416.5, 427, 437.5, 437.5, 437.5, 437.5,
    427, 416.5, 406, 395.5, 374.5, 364, 350.5, 343, 332.5, 322, 322, 322, 322, 332.5, 343,
    353.5, 353.5, 353.5, 353.5, 343, 332.5, 322, 322, 322, 364, 374.5, 427, 437.5, 437.5, 437.5,
    437.5, 427, 416.5, 406, 395.5, 385, 374.5, 364, 353.5, 343, 332.5, 322, 311.5, 301,
    
    287,//not taqi but black 
   
    280, 269.5, 259, 248.5, 238, 227.5, 217, 206.5, 195, 183.5, 172, 172, 172, 172, 182.5,
    193, 193, 193, 193, 182.5, 172, 172, 172, 172, 182.5, 193, 203.5, 214, 235, 245.5, 256, 266.5,
    277, 287.5, 287.5, 287.5, 287.5, 277, 266.5, 256, 256, 256, 256, 266.5, 277, 287.5, 287.5, 287.5,
    245.5, 235, 203.5, 214, 224.5, 224.5, 224.5, 224.5, 224.5, 224.5, 224.5, 224.5, 224.5,
    224.5, 224.5, 224.5, 224.5, 224.5, 224.5, 224.5, 224.5, 224.5, 224.5, 224.5, 224.5, 224.5,
    224.5, 224.5, 
    //black
    224.5,299,310.5,385,437.5,322,224.5,290,234,172,360,287.5,287.5,319.5,
    290.5,//285,295,310,315,275,303,//taqi but colored
    //teleport
    156,161.5,172,182.5,193,203.5,214,224.5,235,245.5,256,350.5,362,373.5,395.5, 406, 416.5, 427, 437.5, 446,
     //middle
    256,256,256,256,256,256,256,256,266.5, 277, 287.5, 292.5,303, 313.5, 319, 329.5, 340, 350.5,
    350.5, 350.5, 350.5, 350.5, 350.5, 350.5, 350.5,340,329.5, 319, 308.5, 298, 287.5, 277, 266.5,
    303,303,303,
    319,287.5
    
    

};
double center_y[] = {
    // right up right
    361,361,361,361,361,361,361,346,335.5,325,314.5,304,293.5,283,283,283, 283, 283,
    314.5,314.5,314.5,314.5,
    //right up left
    361, 361, 361, 361, 361, 361,346,335.5,325,314.5,314.5, 314.5, 314.5, 314.5, 314.5,
    314.5, 314.5, 
    //left up right
    361,361, 361, 361, 361, 361, 361, 346, 335.5,325,314.5, 314.5, 314.5, 314.5, 314.5, 314.5,
    //left up left
    361, 361, 361, 361, 361,346,335.5,325,304,293.5,283,283,283,283,283,
    314.5, 314.5, 314.5, 314.5, 314.5,
    //L
    304,293.5,283,283,283,283,
    304,293.5,283,283,283,283,
    //taqi
    346,335.5,325,314.5, 304, 293.5, 283, 272.5, 262, 251.5, 241, 230.5, 220, 209.5, 199, 187.5, 177, 166.5, 156,
    145.5, 135, 124.5, 114, 103.5, 93, 93, 93, 93, 103.5, 114, 124.5, 124.5, 124.5, 135, 145.5, 156, 156, 
    156, 156, 156, 156, 156, 156, 156, 156, 156, 145.5, 135, 124.5, 124.5, 124.5, 124.5, 114, 103.5,
    93, 93, 93, 93, 82.5, 72, 124.5, 124.5, 93, 93, 82.5, 72, 61.5, 61.5, 61.5, 61.5, 61.5, 61.5, 61.5,
    61.5, 61.5, 61.5, 61.5, 61.5, 61.5, 61.5, 61.5, 61.5, 61.5, 61.5, 61.5, 61.5, 61.5, 61.5, 61.5, 61.5, 
    61.5, 61.5, 72, 82.5, 93, 93, 93, 103.5, 114, 124.5, 124.5, 124.5, 135, 145.5, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 145.5, 135, 124.5, 124.5, 124.5, 124.5, 114, 103.5, 93, 93, 93, 
    93, 82.5, 72, 124.5, 124.5, 93, 93, 93, 103.5, 114, 124.5, 135, 145.5, 156, 166.5, 177,
    187.5, 198, 208.5, 219, 229.5, 240, 250.5, 261, 271.5, 283, 292.5, 303, 314.5, 324, 334.5, 345 ,
    //black
    124.5,124.5,350.5,350.5,350.5,350.5,350.5,314.5,350.5,156,283,273,273,61.5,//219,219,219,219,219,219,
    //teleport
    219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,
    //middle
    166.5,177,187.5,198,208.5,229.5,240,251.5,251.5,251.5,251.5,251.5,251.5,251.5,251.5,251.5,251.5,251.5,
    240, 229.5, 208.5, 198, 187.5, 177, 166.5,187.5,187.5, 187.5, 187.5, 187.5, 187.5, 187.5, 187.5,
    241,230.5,219,
    263,263
    
};

double radii[] = {
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 0, 1.5,
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5,
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5,
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5,   0, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5,//259
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5,
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5,
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5,
    1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5,
    0,0,0,0,0,0,0,0,0,0,0,0,0,1.5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0
};
int load_r[3] = {5, 5, 5};
/*
function iDraw() is called again and again by the system.
*/
void initialize_game(){
    level = 1;
    game_initialized = 0;
    //page_number = 1;
    text_movement = 0;
    pacman_velocity = 2;
    ghost_velocity = 2;
    pacman_lives = 3;
    pacman_score = 0;
    is_game_over = false;
    is_game_won = false;
    is_sound_on = true;
    
    is_mouse_on_about_button = false;
    is_mouse_on_leaderboard_button = false;
    is_mouse_on_play_button = false;
    
    boro_bichi = 4;
    //highscore = 0;
    eaten_dot_count = 0;
    leaderboard_count = 0;
    max_score = 0;
    min_score = 999999;
    
    scatter_mode_duration = 7;

}
void initialize_level() {
    idx = 0;
    game_initialized=1;
    x_pacman = 295, y_pacman = 115;
    x_pacman_center = 303, y_pacman_center = 123;
    x_blinky = 295, y_blinky = 245;
    x_blinky_center = 303, y_blinky_center = 253;
    x_pinky = 295, y_pinky = 210;
    x_pinky_center = 303, y_pinky_center = 218;
    x_inky = 275, y_inky = 210;
    x_inky_center = 283, y_inky_center = 218;
    x_clayde = 315, y_clayde = 210;
    x_clayde_center = 323, y_clayde_center = 218;
    
    game_over_counter = 0;
    is_frightened_mode = 0;
    is_healing_mode = 0;
    is_afraid_mode = 0;
    is_blinky_eaten = 0;
    is_pinky_eaten = 0;
    is_inky_eaten = 0;
    is_clayde_eaten = 0;
    is_pacman_moving_left = 0;
    is_pacman_moving_right = 0;
    is_pacman_moving_up = 0;
    is_pacman_moving_down = 0;
    is_blinky_moving_left = 0;
    is_blinky_moving_right = 1;
    is_blinky_moving_up = 0;
    is_blinky_moving_down = 0;
    is_pinky_moving_left = 0;
    is_pinky_moving_right = 0;
    is_pinky_moving_up = 1;
    is_pinky_moving_down = 0;
    is_inky_moving_left = 0;
    is_inky_moving_right = 1;
    is_inky_moving_up = 0;
    is_inky_moving_down = 0;
    is_clayde_moving_left = 1;
    is_clayde_moving_right = 0;
    is_clayde_moving_up = 0;
    is_clayde_moving_down = 0;
    pacman_image = "pac_asset/right/tile002.png";
    blinky_image = "pac_asset/blinky/right/tile002.png";
    pinky_image = "pac_asset/pinky/down/tile002.png";
    inky_image = "pac_asset/inky/up/tile002.png";
    clayde_image = "pac_asset/clayde/up/tile002.png";
    pacman_left_index = 0;
    pacman_right_index = 0;
    pacman_up_index = 0;
    pacman_down_index = 0;
    blinky_left_index = 0;
    blinky_right_index = 0;
    blinky_up_index = 0;
    blinky_down_index = 0;
    pinky_left_index = 0;
    pinky_right_index = 0;
    pinky_up_index = 0;
    pinky_down_index = 0;
    inky_left_index = 0;
    inky_right_index = 0;
    inky_up_index = 0;
    inky_down_index = 0;
    clayde_left_index = 0;
    clayde_right_index = 0;
    clayde_up_index = 0;
    clayde_down_index = 0;
    nearest_dot_forward_idx = 0;
    blink_idx = 0;
    load_idx = 0;
    x_pacman_loading = 250;
    y_pacman_loading = 219;
    load_counter = 0;
    x_target_blinky = 463;
    x_target_pinky = 170;
    x_target_inky = 165;
    x_target_clayde = 433;
    y_target_blinky = 389;
    y_target_pinky = 389;
    y_target_inky = 34;
    y_target_clayde = 34;
    is_pacman_dying = false;
    pacman_dying_frame = 0;
    chase_mode_cnt = 0;
    pacman_dying_direction = nullptr;
    time_counter = 0;
    is_scatter_mode = 1;
    is_chase_mode = 0;
    scatter_mode_counter = 0;
    chase_mode_counter = 0;
    frightened_mode_counter = 0;
    healing_idx = 0;
    afraid_idx = 0;
    inky_released = 0;
    clayde_released = 0;
    special_point_count = 0;
    random_index = 0;
    load_r[0] = 5;
    load_r[1] = 5;
    load_r[2] = 5;
    

    double temp_radii[] = {
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 0, 1.5,
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5,
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5,
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5,   0, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5,//259
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5,
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5,
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5,
        1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5,
        0,0,0,0,0,0,0,0,0,0,0,0,0,1.5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0
    };
    for(int i = 0; i < 259; i++){
        radii[i] = temp_radii[i];
    }
}
int count_dots() {
    int count = 0;
    for (int i = 0; i < 259; i++) {
        if (radii[i] == 1.5 || radii[i] == 6) count++;
    }
    return count;
}
void create_special_points() {
    int available = 0;
    for(int i = 0; i < 259; i++) {
        if(radii[i] == 1.5) available++;
    }
    if(available == 0) return; 

    int tries = 0;
    do {
        random_index = rand() % 259;
        tries++;
        if (tries > 259) return;
    } while(radii[random_index] != 1.5);

    radii[random_index] = 6;
    special_point_count++;
}
int read_highscore(const char *filename) {
    FILE *file = fopen(filename, "r");
    int highScore = 0;

    if (file != NULL) {
        fscanf(file, "%d", &highScore);
        fclose(file);
    }
    return highScore;
}
void writeHighScore(const char *filename, int score) {
    FILE *file = fopen(filename, "w");
    if (file != NULL) {
        fprintf(file, "%d", score);
        fclose(file);
    }
}
void sort_leaderboard() {
    for (int i = 0; i < leaderboard_count - 1; i++) {
        for (int j = i + 1; j < leaderboard_count; j++) {
            if (leaderboard_scores[j] > leaderboard_scores[i]) {
                // Swap scores
                int temp_score = leaderboard_scores[i];
                leaderboard_scores[i] = leaderboard_scores[j];
                leaderboard_scores[j] = temp_score;
                // Swap names
                char temp_name[NAME_LEN];
                strcpy(temp_name, leaderboard_names[i]);
                strcpy(leaderboard_names[i], leaderboard_names[j]);
                strcpy(leaderboard_names[j], temp_name);
            }
        }
    }
}
void read_leaderboard(const char* filename) {
    FILE* file = fopen(filename, "r");
    leaderboard_count = 0;
    if (file) {
        while (fscanf(file, "%31s %d", leaderboard_names[leaderboard_count], &leaderboard_scores[leaderboard_count]) == 2 && leaderboard_count < MAX_ENTRIES) {
            max_score = leaderboard_scores[leaderboard_count] > max_score ? leaderboard_scores[leaderboard_count] : max_score;
            min_score = leaderboard_scores[leaderboard_count] < min_score ? leaderboard_scores[leaderboard_count] : min_score;
            leaderboard_count++;
        }
        fclose(file);
    }
   
}
void write_leaderboard(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file) {
        for (int i = 0; i < 10; i++) {
            fprintf(file, "%s %d\n", leaderboard_names[i], leaderboard_scores[i]);
        }
        fclose(file);
    }
}
void add_score_to_leaderboard(const char* filename) {
    leaderboard_scores[leaderboard_count] = pacman_score;
    strcpy(leaderboard_names[leaderboard_count], player_name);
    leaderboard_count++;
    sort_leaderboard();
    write_leaderboard(filename);

}
void show_leaderboard() {
    iClear();
    iText(220, 380, "LEADERBOARD", GLUT_BITMAP_TIMES_ROMAN_24);
    iSetColor(255, 215, 0);
    for (int i = 0; i < 10; i++) {
        iSetColor(rand()%255,rand()% 255,rand()% 255);
        char buf[64];
        sprintf(buf, "%-2d| %-20s | %-7d", i + 1, leaderboard_names[i], leaderboard_scores[i]);
        iText(200, 340 - i * 30, buf, GLUT_BITMAP_9_BY_15);
    }
}
void chase_mode(){
    is_scatter_mode = 0;
    is_chase_mode = 1;
    //iResumeTimer(1);
    printf("Chase Mode\n");
    x_target_blinky = x_pacman_center;
    y_target_blinky = y_pacman_center;
    x_target_pinky = x_pacman_center+40;
    y_target_pinky = y_pacman_center;
    x_target_inky = (x_pacman_center+x_blinky_center)/2;
    y_target_inky = (y_pacman_center+y_blinky_center)/2;
    x_target_clayde = x_pacman_center-40;
    y_target_clayde = y_pacman_center;
    chase_mode_cnt++;
    if(chase_mode_cnt >= 3){
        chase_mode_cnt = 0;
    }

}
void scatter_mode()
{
    is_scatter_mode = 1;
    is_chase_mode = 0;
    //iPauseTimer(1);
    printf("Scatter Mode\n");
    x_target_blinky = 463;
    y_target_blinky = 389;
    x_target_pinky = 170;
    y_target_pinky = 389;
    x_target_inky = 165;
    y_target_inky = 34;
    x_target_clayde = 433;
    y_target_clayde = 34;
    //iResumeTimer(1);
}
void initialize_pacman_position()
{
    x_pacman = 295;
    y_pacman = 115;
    x_pacman_center = x_pacman + 8;
    y_pacman_center = y_pacman + 8;
}

void set_direction(int left, int right, int up, int down, const char* character)
{
    if(strcmp(character, "pacman") == 0){
        is_pacman_moving_right = right;
        is_pacman_moving_left = left;
        is_pacman_moving_up = up;
        is_pacman_moving_down = down;
    }
    else if(strcmp(character, "blinky") == 0) {
        is_blinky_moving_right = right;
        is_blinky_moving_left = left;
        is_blinky_moving_up = up;
        is_blinky_moving_down = down;
    }
    else if(strcmp(character, "pinky") == 0) {
        is_pinky_moving_right = right;
        is_pinky_moving_left = left;
        is_pinky_moving_up = up;
        is_pinky_moving_down = down;
    }
    else if(strcmp(character, "inky") == 0) {
        is_inky_moving_right = right;
        is_inky_moving_left = left;
        is_inky_moving_up = up;
        is_inky_moving_down = down;
    }
    else if(strcmp(character, "clayde") == 0) {
        is_clayde_moving_right = right;
        is_clayde_moving_left = left;
        is_clayde_moving_up = up;
        is_clayde_moving_down = down;
    }
}
int is_point_available(double *x_character, double *y_character, double *x_center, double *y_center, int is_moving_left, int is_moving_right, int is_moving_up, int is_moving_down)
{   
    if(x_pacman_center == 437.5 && y_pacman_center==361){
        nearest_dot_forward_idx = 5;      
    }
    if(is_moving_left){
        for(unsigned int i = 0;i < sizeof(center_x)/sizeof(center_x[0]);i++){
            if(*x_center - center_x[i] <= 12 && *x_center - center_x[i] > 0 && abs(*y_center - center_y[i])<= 1.5){
                nearest_dot_forward_idx = i;
                //printf("LEFT: dx = %.1lf, dy = %.1lf\n", *x_center , abs(*y_center));
                *y_center = center_y[i];
                *y_character = center_y[i] - 8;
                return 1;
            }
        }
        return 0;
    }
    else if(is_moving_right){
        for(unsigned int i = 0;i < sizeof(center_x)/sizeof(center_x[0]);i++){
            if(center_x[i] - *x_center<= 12 && center_x[i] - *x_center > 0  && abs(*y_center - center_y[i])<= 1.5){
                nearest_dot_forward_idx = i;
                //printf("RIGHT: dx = %.1lf, dy = %.1lf\n", *x_center, abs(*y_center));
                *y_center = center_y[i];
                *y_character = center_y[i] - 8;
                return 1;
            }
        }
        return 0;
    }
    else if(is_moving_up){
        for(unsigned int i = 0;i < sizeof(center_x)/sizeof(center_x[0]);i++){
            if(center_y[i] - *y_center <= 12 && center_y[i] - *y_center > 0 && abs(*x_center - center_x[i])<= 1.5){
                nearest_dot_forward_idx = i;
                //printf("UP: dx = %.1lf, dy = %.1lf\n", abs(*x_center), *y_center);
                *x_center = center_x[i];
                *x_character = center_x[i]-8;
                    return 1;
            }
        }
        return 0;
    }
    else if(is_moving_down){    
        for(unsigned int i = 0;i < sizeof(center_x)/sizeof(center_x[0]);i++){
            if(*y_center - center_y[i] <= 12 && *y_center - center_y[i] > 0 && abs(*x_center - center_x[i])<= 1.5){
                nearest_dot_forward_idx = i;
                //printf("DOWN: dx = %.1lf, dy = %.1lf\n", abs(*x_center),  *y_center);
                *x_center = center_x[i];
                *x_character = center_x[i] - 8;
                return 1;
            }
        }
        return 0;
    }
    else{
        return 0;
    }
}
void frightened_mode(){
    
    printf("Frightened Mode\n");
    // Reset ghost movement flags
    if(frightened_mode_counter == 1){
        set_direction(is_blinky_moving_right, is_blinky_moving_left, is_blinky_moving_down, is_blinky_moving_up, "blinky");
        set_direction(is_pinky_moving_right, is_pinky_moving_left, is_pinky_moving_down, is_pinky_moving_up, "pinky");
        set_direction(is_inky_moving_right, is_inky_moving_left, is_inky_moving_down, is_inky_moving_up, "inky");
        set_direction(is_clayde_moving_right, is_clayde_moving_left, is_clayde_moving_down, is_clayde_moving_up, "clayde");
    }
    // Randomly set ghost movement directions in frightened mode
    int random_direction = rand() % 4; // 0: left, 1: right, 2: up, 3: down
    if(random_direction == 0 && is_point_available(&x_blinky, &y_blinky, &x_blinky_center, &y_blinky_center, 1, 0, 0, 0)) {
        set_direction(1, 0, 0, 0, "blinky");
    } else if(random_direction == 1 && is_point_available(&x_blinky, &y_blinky, &x_blinky_center, &y_blinky_center, 0, 1, 0, 0)) {
        set_direction(0, 1, 0, 0, "blinky");
    } else if(random_direction == 2 && is_point_available(&x_blinky, &y_blinky, &x_blinky_center, &y_blinky_center, 0, 0, 1, 0)) {
        set_direction(0, 0, 1, 0, "blinky");
    } else if(random_direction == 3 && is_point_available(&x_blinky, &y_blinky, &x_blinky_center, &y_blinky_center, 0, 0, 0, 1)) {
        set_direction(0, 0, 0, 1, "blinky");
    }
    random_direction = rand() % 4;
    if(random_direction == 0 && is_point_available(&x_pinky, &y_pinky, &x_pinky_center, &y_pinky_center, 1, 0, 0, 0)) {
        set_direction(1, 0, 0, 0, "pinky");
    } else if(random_direction == 1 && is_point_available(&x_pinky, &y_pinky, &x_pinky_center, &y_pinky_center, 0, 1, 0, 0)) {
        set_direction(0, 1, 0, 0, "pinky");
    } else if(random_direction == 2 && is_point_available(&x_pinky, &y_pinky, &x_pinky_center, &y_pinky_center, 0, 0, 1, 0)) {
        set_direction(0, 0, 1, 0, "pinky");
    } else if(random_direction == 3 && is_point_available(&x_pinky, &y_pinky, &x_pinky_center, &y_pinky_center, 0, 0, 0, 1)) {
        set_direction(0, 0, 0, 1, "pinky");
    }
    random_direction = rand() % 4;
    if(random_direction == 0 && is_point_available(&x_inky, &y_inky, &x_inky_center, &y_inky_center, 1, 0, 0, 0)) {
        set_direction(1, 0, 0, 0, "inky");
    } else if(random_direction == 1 && is_point_available(&x_inky, &y_inky, &x_inky_center, &y_inky_center, 0, 1, 0, 0)) {
        set_direction(0, 1, 0, 0, "inky");
    } else if(random_direction == 2 && is_point_available(&x_inky, &y_inky, &x_inky_center, &y_inky_center, 0, 0, 1, 0)) {
        set_direction(0, 0, 1, 0, "inky");
    } else if(random_direction == 3 && is_point_available(&x_inky, &y_inky, &x_inky_center, &y_inky_center, 0, 0, 0, 1)) {
        set_direction(0, 0, 0, 1, "inky");
    }
    random_direction = rand() % 4;
    if(random_direction == 0 && is_point_available(&x_clayde, &y_clayde, &x_clayde_center, &y_clayde_center, 1, 0, 0, 0)) {
        set_direction(1, 0, 0, 0, "clayde");
    } else if(random_direction == 1 && is_point_available(&x_clayde, &y_clayde, &x_clayde_center, &y_clayde_center, 0, 1, 0, 0)) {
        set_direction(0, 1, 0, 0, "clayde");
    } else if(random_direction == 2 && is_point_available(&x_clayde, &y_clayde, &x_clayde_center, &y_clayde_center, 0, 0, 1, 0)) {
        set_direction(0, 0, 1, 0, "clayde");
    } else if(random_direction == 3 && is_point_available(&x_clayde, &y_clayde, &x_clayde_center, &y_clayde_center, 0, 0, 0, 1)) {
        set_direction(0, 0, 0, 1, "clayde");
    }
    // Resume the timer for ghost movement
    //iResumeTimer(1);
}
void dot_vanisher()
{  
    if(radii[nearest_dot_forward_idx]== 1.5){
        pacman_score += 10;
        eaten_dot_count++;
    }
    else if(radii[nearest_dot_forward_idx] == 6){
        pacman_score += 50;
        is_frightened_mode = 1;
        radii[nearest_dot_forward_idx] = 0;
        eaten_dot_count++;
        if(special_point_count < boro_bichi) create_special_points();
        frightened_mode();
    }
    else if(radii[nearest_dot_forward_idx] == 0){
        return;
    }
    radii[nearest_dot_forward_idx] = 0;
}
bool is_colliding_with_ghost()
{
    int dx = x_pacman_center - x_blinky_center;
    int dy = y_pacman_center - y_blinky_center;
    if(!is_blinky_eaten){
        if(dx*dx + dy*dy <= 16*16){
            if(is_frightened_mode){
                is_blinky_eaten = 1;
            }
            return true;
        }
    }
    dx = x_pacman_center - x_pinky_center;
    dy = y_pacman_center - y_pinky_center;
    if(!is_pinky_eaten){
        if(dx*dx + dy*dy <= 16*16){
            if(is_frightened_mode){
                is_pinky_eaten = 1;
            }
            return true;
        }
    }
    dx = x_pacman_center - x_inky_center;
    dy = y_pacman_center - y_inky_center;
    if(!is_inky_eaten){
        if(dx*dx + dy*dy <= 16*16){
            if(is_frightened_mode){
                is_inky_eaten = 1;
            }
            return true;
        }
    }
    dx = x_pacman_center - x_clayde_center;
    dy = y_pacman_center - y_clayde_center;
    if(!is_clayde_eaten){
        if(dx*dx + dy*dy <= 16*16){
            if(is_frightened_mode){
                is_clayde_eaten = 1;
            }
            return true;
        }
    }
    return false;
}
bool is_colliding_with_dot()
{
    if(radii[nearest_dot_forward_idx] != 0){
        int dx = x_pacman_center - center_x[nearest_dot_forward_idx];
        int dy = y_pacman_center - center_y[nearest_dot_forward_idx];
        if(dx*dx + dy*dy <= (8+radii[nearest_dot_forward_idx])*(8+radii[nearest_dot_forward_idx])){
            return true;
        }
        else{
            return false;
        }
    }
    return false;
}
void clayde_movement()
{
    if(x_clayde_center >= 443){
        x_clayde_center = 156 +8;
        x_clayde = 156;
    }
    if(x_clayde_center <= 156){
        x_clayde_center = 443;
        x_clayde = 443 - 8;
    }
    if(is_point_available(&x_clayde,&y_clayde,&x_clayde_center, &y_clayde_center, is_clayde_moving_left, is_clayde_moving_right, is_clayde_moving_up, is_clayde_moving_down)){
        if(is_clayde_moving_left){
            x_clayde -= ghost_velocity;
            clayde_image = clayde_left[clayde_left_index];
            clayde_left_index = (clayde_left_index + 1) % 2;
        }
        else if(is_clayde_moving_right){
            x_clayde += ghost_velocity;
            clayde_image = clayde_right[clayde_right_index];
            clayde_right_index = (clayde_right_index + 1) % 2;
        }
        else if(is_clayde_moving_up){
            y_clayde += ghost_velocity;
            clayde_image = clayde_up[clayde_up_index];
            clayde_up_index = (clayde_up_index + 1) % 2;
        }
        else if(is_clayde_moving_down){
            y_clayde -= ghost_velocity;
            clayde_image = clayde_down[clayde_down_index];
            clayde_down_index = (clayde_down_index + 1) % 2;
        }
    }
    if(x_clayde_center == 303 && abs(y_clayde_center - 217.5) <= 5){
        is_clayde_moving_left = 0;
        is_clayde_moving_right = 0;
        is_clayde_moving_up = 1;
        is_clayde_moving_down = 0;
    }
}
void inky_movement()
{
    if(x_inky_center >= 443){
        x_inky_center = 156 +8;
        x_inky = 156;
    }
    if(x_inky_center <= 156){
        x_inky_center = 443;
        x_inky = 443 - 8;
    }
    if(is_point_available(&x_inky, &y_inky, &x_inky_center, &y_inky_center, is_inky_moving_left, is_inky_moving_right, is_inky_moving_up, is_inky_moving_down)){
        if(is_inky_moving_left){
            x_inky -= ghost_velocity;
            inky_image = inky_left[inky_left_index];
            inky_left_index = (inky_left_index + 1) % 2;
        }
        else if(is_inky_moving_right){
            x_inky += ghost_velocity;
            inky_image = inky_right[inky_right_index];
            inky_right_index = (inky_right_index + 1) % 2;
        }
        else if(is_inky_moving_up){
            y_inky += ghost_velocity;
            inky_image = inky_up[inky_up_index];
            inky_up_index = (inky_up_index + 1) % 2;
        }
        else if(is_inky_moving_down){
            y_inky -= ghost_velocity;
            inky_image = inky_down[inky_down_index];
            inky_down_index = (inky_down_index + 1) % 2;
        }
    }
    if(x_inky_center == 303 && abs(y_inky_center - 217.5) <= 5){
        is_inky_moving_left = 0;
        is_inky_moving_right = 0;
        is_inky_moving_up = 1;
        is_inky_moving_down = 0;
    }
}
void pinky_movement()
{
    if(x_pinky_center >= 443){
        x_pinky_center = 156 +8;
        x_pinky = 156;
    }
    if(x_pinky_center <= 156){
        x_pinky_center = 443;
        x_pinky = 443 - 8;
    }
    if(is_point_available(&x_pinky, &y_pinky, &x_pinky_center, &y_pinky_center, is_pinky_moving_left, is_pinky_moving_right, is_pinky_moving_up, is_pinky_moving_down)){
        if(is_pinky_moving_left){
            x_pinky -= ghost_velocity;
            pinky_image = pinky_left[pinky_left_index];
            pinky_left_index = (pinky_left_index + 1) % 2;
        }
        else if(is_pinky_moving_right){
            x_pinky += ghost_velocity;
            pinky_image = pinky_right[pinky_right_index];
            pinky_right_index = (pinky_right_index + 1) % 2;
        }
        else if(is_pinky_moving_up){
            y_pinky += ghost_velocity;
            pinky_image = pinky_up[pinky_up_index];
            pinky_up_index = (pinky_up_index + 1) % 2;
        }
        else if(is_pinky_moving_down){
            y_pinky -= ghost_velocity;
            pinky_image = pinky_down[pinky_down_index];
            pinky_down_index = (pinky_down_index + 1) % 2;
        }
    }
    if(x_pinky_center == 303 && abs(y_pinky_center - 217.5) <= 5){
        is_pinky_moving_left = 0;
        is_pinky_moving_right = 0;
        is_pinky_moving_up = 1;
        is_pinky_moving_down = 0;
    }
}
void blinky_movement()
{
    if(x_blinky_center >= 443){
        x_blinky_center = 156 +8;
        x_blinky = 156;
    }
    if(x_blinky_center <= 156){
        x_blinky_center = 443;
        x_blinky = 443 - 8;
    }
    if(is_point_available(&x_blinky, &y_blinky, &x_blinky_center, &y_blinky_center, is_blinky_moving_left, is_blinky_moving_right, is_blinky_moving_up, is_blinky_moving_down)){
        if(is_blinky_moving_left){
            x_blinky -= ghost_velocity;
            blinky_image = blinky_left[blinky_left_index];
            blinky_left_index = (blinky_left_index + 1) % 2;
            
        }
        else if(is_blinky_moving_right){
            x_blinky += ghost_velocity;
            blinky_image = blinky_right[blinky_right_index];
            blinky_right_index = (blinky_right_index + 1) % 2;
        }
        else if(is_blinky_moving_up){
            y_blinky += ghost_velocity;
            blinky_image = blinky_up[blinky_up_index];
            blinky_up_index = (blinky_up_index + 1) % 2;
        }
        else if(is_blinky_moving_down){
            y_blinky -= ghost_velocity;
            blinky_image = blinky_down[blinky_down_index];
            blinky_down_index = (blinky_down_index + 1) % 2;
        }  
    }
    if(x_blinky_center == 303 && abs(y_blinky_center - 217.5) <= 5){
        is_blinky_moving_left = 0;
        is_blinky_moving_right = 0;
        is_blinky_moving_up = 1;
        is_blinky_moving_down = 0;
    }
}

void show_pacman_dying(const char* direction)
{
    is_pacman_dying = true;
    set_direction(0, 0, 0, 0, "pacman");
    pacman_dying_frame = 0;
    pacman_dying_direction = direction;
}
void pacman_movement()
{
    if(x_pacman_center >= 443){
        x_pacman_center = 156 +8;
        x_pacman = 156;
    }
    if(x_pacman_center <= 156){
        x_pacman_center = 443;
        x_pacman = 443 - 8;
    }
    if(is_point_available(&x_pacman, &y_pacman, &x_pacman_center, &y_pacman_center, is_pacman_moving_left, is_pacman_moving_right, is_pacman_moving_up, is_pacman_moving_down)){
        if(is_pacman_moving_left){
            x_pacman -= pacman_velocity;
            pacman_image = pacman_left[pacman_left_index];
            pacman_left_index = (pacman_left_index + 1) % 4;
            if(is_colliding_with_ghost() && !is_pacman_dying){
                if(!is_frightened_mode){
                    if(pacman_lives > 1){
                        show_pacman_dying("left");
                        pacman_lives--;
                        // initialize_pacman_position();
                    }
                    else{
                        show_pacman_dying("left");
                        is_game_over = true;
                    }
                }
            }
            if(is_colliding_with_dot()){
                dot_vanisher();
            }
        }
        else if(is_pacman_moving_right){
            x_pacman += pacman_velocity;
            pacman_image = pacman_right[pacman_right_index];
            pacman_right_index = (pacman_right_index + 1) % 4;
            if(is_colliding_with_ghost() && !is_pacman_dying){
                if(!is_frightened_mode){
                    if(pacman_lives > 1){
                        show_pacman_dying("right");
                        pacman_lives--;
                        // initialize_pacman_position();
                    }
                    else{
                        show_pacman_dying("right");
                        is_game_over = true;
                    }
                }
            }
            if(is_colliding_with_dot()){
                dot_vanisher();
            }
        }
        else if(is_pacman_moving_up){
            y_pacman += pacman_velocity;
            pacman_image = pacman_up[pacman_up_index];
            pacman_up_index = (pacman_up_index + 1) % 4;
            if(is_colliding_with_ghost() && !is_pacman_dying){
                if(!is_frightened_mode){
                    if(pacman_lives > 1){
                        show_pacman_dying("up");
                        pacman_lives--;
                        // initialize_pacman_position();
                    }
                    else{
                        show_pacman_dying("up");
                        is_game_over = true;
                    }
                }
            }
            if(is_colliding_with_dot()){
                dot_vanisher();
            }
        }
        else if(is_pacman_moving_down){
            y_pacman -= pacman_velocity;
            pacman_image = pacman_down[pacman_down_index];
            pacman_down_index = (pacman_down_index + 1) % 4;
            if(is_colliding_with_ghost() && !is_pacman_dying){
                if(!is_frightened_mode){       
                    if(pacman_lives > 1){
                        show_pacman_dying("down");
                        pacman_lives--;
                        // initialize_pacman_position();
                    }
                    else{
                        show_pacman_dying("down");
                        is_game_over = true;
                    }
                }
            }
            if(is_colliding_with_dot()){
                dot_vanisher();
            }
        }
    }
}
double distance(double x1, double y1, double x2, double y2)
{
    //printf("sqrt = %.1lf\n", sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)));
    return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}
void chase_target(double x_target_ghost, double y_target_ghost,double *x_ghost,double *y_ghost, double *x_ghost_center, double *y_ghost_center ,
                   int *is_ghost_moving_left, int *is_ghost_moving_right, int *is_ghost_moving_up, int *is_ghost_moving_down, const char* ghost_name)
{
    int dir;
    double min = 10000000.0;
    if(*is_ghost_moving_left){
        if(is_point_available(x_ghost, y_ghost, x_ghost_center, y_ghost_center, 1, 0, 0, 0)){
            if(min > distance(x_target_ghost, y_target_ghost, *x_ghost_center - 1.5, *y_ghost_center)){
                min = distance(x_target_ghost, y_target_ghost, *x_ghost_center - 1.5, *y_ghost_center);
                dir = 0;
            }
        }
        if(is_point_available(x_ghost, y_ghost, x_ghost_center, y_ghost_center, 0, 0, 1, 0)){
            if(min > distance(x_target_ghost, y_target_ghost, *x_ghost_center, *y_ghost_center + 1.5)){
                min = distance(x_target_ghost, y_target_ghost, *x_ghost_center, *y_ghost_center + 1.5);
                dir = 2;
            }
        }
        if(is_point_available(x_ghost, y_ghost, x_ghost_center, y_ghost_center, 0, 0, 0, 1)){
            if(min > distance(x_target_ghost, y_target_ghost, *x_ghost_center, *y_ghost_center - 1.5)){
                min = distance(x_target_ghost, y_target_ghost, *x_ghost_center, *y_ghost_center - 1.5);
                dir = 3;
            }
        }
        if(dir == 0) set_direction(1, 0, 0, 0, ghost_name);//, printf("min distance: %lf\n", min);
        else if(dir == 2) set_direction(0, 0, 1, 0, ghost_name);//, printf("min distance: %lf\n", min);
        else if(dir == 3) set_direction(0, 0, 0, 1, ghost_name);//, printf("min distance: %lf\n", min);
        return;
    }
    else if(*is_ghost_moving_right){
        if(is_point_available(x_ghost, y_ghost, x_ghost_center, y_ghost_center, 0, 1, 0, 0)){
            if(min > distance(x_target_ghost, y_target_ghost, *x_ghost_center + 1.5, *y_ghost_center)){
                min = distance(x_target_ghost, y_target_ghost, *x_ghost_center + 1.5, *y_ghost_center);
                dir = 1;
            }
        }
        if(is_point_available(x_ghost, y_ghost, x_ghost_center, y_ghost_center, 0, 0, 1, 0)){
            if(min > distance(x_target_ghost, y_target_ghost, *x_ghost_center, *y_ghost_center + 1.5)){
                min = distance(x_target_ghost, y_target_ghost, *x_ghost_center, *y_ghost_center + 1.5);
                dir = 2;
            }
        }
        if(is_point_available(x_ghost, y_ghost, x_ghost_center, y_ghost_center, 0, 0, 0, 1)){
            if(min > distance(x_target_ghost, y_target_ghost, *x_ghost_center, *y_ghost_center - 1.5)){
                min = distance(x_target_ghost, y_target_ghost, *x_ghost_center, *y_ghost_center - 1.5);
                dir = 3;
            }
        }
        if(dir == 1) set_direction(0, 1, 0, 0, ghost_name);
        else if(dir == 2) set_direction(0, 0, 1, 0, ghost_name);
        else if(dir == 3) set_direction(0, 0, 0, 1 , ghost_name);
        return;
    }
    
    else if(*is_ghost_moving_up){
        if(is_point_available(x_ghost, y_ghost, x_ghost_center, y_ghost_center, 0, 0, 1, 0)){
            if(min > distance(x_target_ghost, y_target_ghost, *x_ghost_center, *y_ghost_center + 1.5)){
                min = distance(x_target_ghost, y_target_ghost, *x_ghost_center, *y_ghost_center + 1.5);
                dir = 2;
            }
        }
        if(is_point_available(x_ghost, y_ghost, x_ghost_center, y_ghost_center, 0, 1, 0, 0)){ 
            if(min > distance(x_target_ghost, y_target_ghost, *x_ghost_center + 1.5, *y_ghost_center)){
                min = distance(x_target_ghost, y_target_ghost, *x_ghost_center + 1.5, *y_ghost_center);
                dir = 1;
            }
        }
        if(is_point_available(x_ghost, y_ghost, x_ghost_center, y_ghost_center, 1, 0, 0, 0)){
            if(min > distance(x_target_ghost, y_target_ghost, *x_ghost_center - 1.5, *y_ghost_center)){
                min = distance(x_target_ghost, y_target_ghost, *x_ghost_center - 1.5, *y_ghost_center);
                dir = 0;
            }
        }
        if(dir == 2) set_direction(0, 0, 1, 0, ghost_name);
        else if(dir == 1) set_direction(0, 1, 0, 0, ghost_name);
        else if(dir == 0) set_direction(1, 0, 0, 0, ghost_name);
        return;
    }
    else if(*is_ghost_moving_down){
        if(is_point_available(x_ghost, y_ghost, x_ghost_center, y_ghost_center, 0, 0, 0, 1)){
            if(min > distance(x_target_ghost, y_target_ghost, *x_ghost_center, *y_ghost_center - 1.5)){
                min = distance(x_target_ghost, y_target_ghost, *x_ghost_center, *y_ghost_center - 1.5);
                dir = 3;
            }
        }
        if(is_point_available(x_ghost, y_ghost, x_ghost_center, y_ghost_center, 0, 1, 0, 0)){
            if(min > distance(x_target_ghost, y_target_ghost, *x_ghost_center + 1.5, *y_ghost_center)){
                min = distance(x_target_ghost, y_target_ghost, *x_ghost_center + 1.5, *y_ghost_center);
                dir = 1;
            }
        }
        if(is_point_available(x_ghost, y_ghost, x_ghost_center, y_ghost_center, 1, 0, 0, 0)){
            if(min > distance(x_target_ghost, y_target_ghost, *x_ghost_center - 1.5, *y_ghost_center)){
                min = distance(x_target_ghost, y_target_ghost, *x_ghost_center - 1.5, *y_ghost_center);
                dir = 0;
            }
        }
        if(dir == 3) set_direction(0, 0, 0 ,1 , ghost_name);
        else if(dir == 1) set_direction(0, 1 ,0 ,0 , ghost_name);
        else if(dir == 0) set_direction(1 ,0 ,0 ,0 , ghost_name);
        return;
    }
    
}
void counter()
{
    // Increment the game counter or perform any other periodic tasks
    time_counter++;
    if(page_number == 2){
        if(is_frightened_mode){
            is_scatter_mode = 0;
            is_chase_mode = 0;
            frightened_mode_counter++;
            frightened_mode();
            if(frightened_mode_counter == 1){
                is_afraid_mode = 1;
                is_healing_mode = 0;

            }
            else if(frightened_mode_counter > 7 && frightened_mode_counter <= 10){
                is_healing_mode = 1;
                is_afraid_mode = 0;
            }
            else if(frightened_mode_counter > 10){
                is_frightened_mode = 0;
                is_healing_mode = 0;
                is_scatter_mode = 1;
                frightened_mode_counter = 0;
            }
        }
        else if(is_scatter_mode){
            scatter_mode_counter++;
            if(scatter_mode_counter >= scatter_mode_duration){
                scatter_mode_counter = 0;
                is_scatter_mode = 0;
                is_chase_mode = 1;
                chase_mode();
            }
        }
        else if(is_chase_mode){
            chase_mode_counter++;
            if(chase_mode_counter >= 20){
                chase_mode_counter = 0;
                is_chase_mode = 0;
                is_scatter_mode = 1;
                scatter_mode();
            }
        }
        
        load_counter++;
    }
    if(is_game_over){
            
            game_over_counter++;
            if(game_over_counter >= 5){
                initialize_game();
                initialize_level();
                read_leaderboard("leaderboard.txt");
                highscore = read_highscore("highscore.txt");
                random_index = rand() % 259;
                while(/*random_index == 6 || random_index == 167 || */ radii[random_index]==0){
                    random_index = rand() % 259;
                }
                radii[random_index] = 6;
                special_point_count++;
                game_over_counter = 0;
                is_game_over = 0;
                page_number = 1;
            }
        }
}
void populate_gem_images() {
    for (int i = 0; i < 10; i++) {
        sprintf(gem_images[i], "pacman_asset/image/inovative/gems/tile%03d.png", 44 + i); 
    }
}
void populate_ghost_images()
{
    for (int i = 0; i < 2; i++)
    {
        // populate blinky images
        sprintf(blinky_right[i], "pac_asset/blinky/right/tile%03d.png", i+1);
        sprintf(blinky_left[i], "pac_asset/blinky/left/tile%03d.png" , i+1);
        sprintf(blinky_up[i], "pac_asset/blinky/up/tile%03d.png", i+1);
        sprintf(blinky_down[i], "pac_asset/blinky/down/tile%03d.png", i+1);

        // populate pinky images
        sprintf(pinky_right[i], "pac_asset/pinky/right/tile%03d.png", i+1);
        sprintf(pinky_left[i], "pac_asset/pinky/left/tile%03d.png" , i+1);
        sprintf(pinky_up[i], "pac_asset/pinky/up/tile%03d.png", i+1);
        sprintf(pinky_down[i], "pac_asset/pinky/down/tile%03d.png", i+1);

        // populate inky images
        sprintf(inky_right[i], "pac_asset/inky/right/tile%03d.png", i+1);
        sprintf(inky_left[i], "pac_asset/inky/left/tile%03d.png" , i+1);
        sprintf(inky_up[i], "pac_asset/inky/up/tile%03d.png", i+1);
        sprintf(inky_down[i], "pac_asset/inky/down/tile%03d.png", i+1);

        // populate clayde images
        sprintf(clayde_right[i], "pac_asset/clayde/right/tile%03d.png", i+1);
        sprintf(clayde_left[i], "pac_asset/clayde/left/tile%03d.png" , i+1);
        sprintf(clayde_up[i], "pac_asset/clayde/up/tile%03d.png", i+1);
        sprintf(clayde_down[i], "pac_asset/clayde/down/tile%03d.png", i+1);
    }
    sprintf(ghost_dead_right, "pac_asset/dead/right/tile%03d.png", 1);
    sprintf(ghost_dead_left, "pac_asset/dead/left/tile%03d.png", 1);
    sprintf(ghost_dead_up, "pac_asset/dead/up/tile%03d.png", 1);
    sprintf(ghost_dead_down, "pac_asset/dead/down/tile%03d.png", 1);

    for(int i = 0;i < 2;i++){
        sprintf(ghost_afraid[i], "pac_asset/frightened/afraid/tile%03d.png", i+1);
    }

    for(int i = 0; i < 4;i++){
        sprintf(ghost_healing[i], "pac_asset/frightened/healing/tile%03d.png", i+1);
    }
}
void populate_pacman_images()
{
    for (int i = 0; i < 4; i++)
    {
        sprintf(pacman_right[i], "pac_asset/right/tile%03d.png", i);
        sprintf(pacman_left[i], "pac_asset/left/tile%03d.png" , i);
        sprintf(pacman_up[i], "pac_asset/up/tile%03d.png", i);
        sprintf(pacman_down[i], "pac_asset/down/tile%03d.png", i);
    }
    for(int i = 0;i < 11;i++){
        sprintf(pacman_dying_right[i], "pac_asset/dying/right/tile%03d.png", i);
        sprintf(pacman_dying_left[i], "pac_asset/dying/left/tile%03d.png", i);
        sprintf(pacman_dying_up[i], "pac_asset/dying/up/tile%03d.png", i);
        sprintf(pacman_dying_down[i], "pac_asset/dying/down/tile%03d.png", i);
    }
    for (int i = 0; i < 4; i++)
    {
        sprintf(game_loading[i], "pacman_asset/image/inovative/loading/tile%03d.png", i);
    }
    for(int i=0; i<3; i++){
        sprintf(maze[i], "pacman_asset/image/inovative/maze/maze%03d.png", i);
    }
}
void iDraw()
{
    // place your drawing codes here
    iClear();
    iShowImage(0,26,"pacman_asset/image/inovative/start/startimage.png");
    iText(250,27, "Tap to continue");
    iText(text_movement, 5, "THE GAME WAS MADE BY TAQI & TANVIR");
    text_movement++;
    text_movement = text_movement % 650;
    if(page_number == 1){
        iClear();
        iShowImage(220,380,"pacman_asset/image/inovative/logo/pacman-logo.png");
        iShowImage(250,300,"pac_asset/right/tile001.png");
        iShowImage(300,300,"pac_asset/blinky/left/tile001.png");
        iShowImage(320,300,"pac_asset/pinky/left/tile001.png");
        iShowImage(340,300,"pac_asset/inky/left/tile001.png");
        iShowImage(360,300,"pac_asset/clayde/left/tile001.png");
        iSetColor(255, 215, 0);
        iRectangle(180, 75, 250, 50);
        iText(220, 95, "      ABOUT", GLUT_BITMAP_TIMES_ROMAN_24);
        iRectangle(180, 150, 250, 50);
        iText(220, 170, "LEADERBOARD", GLUT_BITMAP_TIMES_ROMAN_24);
        iRectangle(180, 225, 250, 50);
        iText(220, 245, "         PLAY", GLUT_BITMAP_TIMES_ROMAN_24);
        if(is_mouse_on_about_button){
            iSetColor(255, 215, 0);
            iFilledRectangle(180, 75, 250, 50);
            iSetColor(0, 0, 0);
            iText(220, 95, "      ABOUT", GLUT_BITMAP_TIMES_ROMAN_24);
        }
        else if(is_mouse_on_leaderboard_button){
            iSetColor(255, 215, 0);
            iFilledRectangle(180, 150, 250, 50);
            iSetColor(0, 0, 0);
            iText(220, 170, "LEADERBOARD", GLUT_BITMAP_TIMES_ROMAN_24);
        }
        else if(is_mouse_on_play_button){
            iSetColor(255, 215, 0);
            iFilledRectangle(180, 225, 250, 50);
            iSetColor(0, 0, 0);
            iText(220, 245, "         PLAY", GLUT_BITMAP_TIMES_ROMAN_24);
        }
        else if(is_mouse_on_pacman){
            iSetColor(255, 215, 0);
            iText(270, 350, "PACMAN", GLUT_BITMAP_HELVETICA_18);
        }
        else if(is_mouse_on_blinky){
            iSetColor(255, 0, 0);
            iText(270, 350, "BLINKY", GLUT_BITMAP_HELVETICA_18);
        }
        else if(is_mouse_on_pinky){
            iSetColor(255, 192, 203);
            iText(270, 350, "PINKY", GLUT_BITMAP_HELVETICA_18);
        }
        else if(is_mouse_on_inky){
            iSetColor(0, 255, 255);
            iText(270, 350, "INKY", GLUT_BITMAP_HELVETICA_18);
        }
        else if(is_mouse_on_clayde){
            iSetColor(255, 165, 0);
            iText(270, 350, "CLAYDE", GLUT_BITMAP_HELVETICA_18);
        }
    }
    if(page_number == 2){
        if(load_counter<5){
            iClear();
            iSetColor(255, 255, 255);
            for(int i = 0;i < 3;i++){
                int load_x = 298 + i*20;
                iFilledCircle(load_x, 219+16, load_r[i]);
            }
            iShowImage(x_pacman_loading,y_pacman_loading,game_loading[load_idx]);
            Sleep(30);
            x_pacman_loading++;
            if(x_pacman_loading >= 266){
                load_r[0]= 0;
            }
            if(x_pacman_loading >= 286){
                load_r[1]= 0;
            }
            if(x_pacman_loading >= 306){
                load_r[2]= 0;
            }
            load_idx++;
            load_idx%=3;
            if(level > 1){
                iText(250, 27, "Level Completed!", GLUT_BITMAP_TIMES_ROMAN_24);
            }
            char levelText[32];
            sprintf(levelText, "Level %d", level);
            iText(250, 57, levelText, GLUT_BITMAP_TIMES_ROMAN_24);
        }
        else{
            iClear();
            iShowImage(220,380,"pacman_asset/image/inovative/logo/pacman-logo.png");
            iShowImage(150,40,"pacman_asset/image/inovative/maze/maze001.png");
            if(level>=1)
                iShowImage(565,0,"pacman_asset/image/inovative/t/tile044 - Copy.png");
            if(level>=2)
                iShowImage(565-35,0,"pacman_asset/image/inovative/t/tile045 - Copy.png");
            if(level>=3)
                iShowImage(565-70,0,"pacman_asset/image/inovative/t/tile046 - Copy.png");
            if(level>=4)
                iShowImage(565-105,0,"pacman_asset/image/inovative/t/tile047 - Copy.png");
            if(level>=5)
                iShowImage(565-140,0,"pacman_asset/image/inovative/t/tile048 - Copy.png");
            if(level>=6)
                iShowImage(565-175,0,"pacman_asset/image/inovative/t/tile049 - Copy.png");
            if(level>=7)
                iShowImage(565-210,0,"pacman_asset/image/inovative/t/tile050 - Copy.png");
            if(level>=8)
                iShowImage(565-245,0,"pacman_asset/image/inovative/t/tile051 - Copy.png");
            if(time_counter == 20 && !inky_released){
                x_inky=295;
                x_inky_center = 295 + 8;
                y_inky=211;
                y_inky_center = 211 + 8;
                inky_released = 1;
            }
            if(time_counter == 30 && !clayde_released){
                x_clayde=295;
                x_clayde_center = 295 + 8;
                y_clayde=211;
                y_clayde_center = 211 + 8;
                clayde_released = 1;
            }
            iSetColor(252,111,3);
            iFilledRectangle(292,240,22,2);
            iSetColor(255, 215, 0);
            char highscoreText[32];
            sprintf(highscoreText, "HIGH SCORE : %d", highscore);
            iText(400, 390, highscoreText,GLUT_BITMAP_HELVETICA_18);
            char scoreText[32];
            sprintf(scoreText, "SCORE : %d", pacman_score);
            iText(50, 390, scoreText, GLUT_BITMAP_HELVETICA_18);
            for(unsigned int i = 0;i < sizeof(center_x)/sizeof(center_x[0]);i++){
                iFilledCircle(center_x[i],center_y[i],radii[i]);
            }
            if(eaten_dot_count >= no_of_dots){
                int gem_idx = (level - 1) % 10;
                iShowImage(303-10, 187.5-10, gem_images[gem_idx]);
                if(abs(x_pacman_center - 303) <= 5 && abs(y_pacman_center - 187.5) <= 5){
                    printf("Level Completed!\n");
                if(!game_initialized) initialize_level();
                    //pacman_velocity = 0;
                    level++;
                    iClear();
                    
                    eaten_dot_count=0;
                    initialize_level();
                    game_initialized = 0;
                    random_index = rand() % 259;
                    while(/*random_index == 6 || random_index == 167 || */ radii[random_index]==0){
                        random_index = rand() % 259;
                    }
                    radii[random_index] = 6;
                    special_point_count++;
                    
                    ghost_velocity++;
                    boro_bichi--;
                    scatter_mode_duration -= 2;
                    scatter_mode_duration = scatter_mode_duration < 0 ? 0 : scatter_mode_duration;
                }
            }
            iShowImage(x_pacman,y_pacman,pacman_image);
            x_pacman_center = x_pacman + 8, y_pacman_center = y_pacman + 8;
            if(!is_blinky_eaten){
                iShowImage(x_blinky, y_blinky, blinky_image);
                x_blinky_center = x_blinky + 8, y_blinky_center = y_blinky + 8;
            }
            if(!is_pinky_eaten){
                iShowImage(x_pinky, y_pinky, pinky_image);
                x_pinky_center = x_pinky + 8, y_pinky_center = y_pinky + 8;
            }
            if(!is_inky_eaten){
                iShowImage(x_inky, y_inky, inky_image);
                x_inky_center = x_inky + 8, y_inky_center = y_inky + 8;
            }
            if(!is_clayde_eaten){
                iShowImage(x_clayde, y_clayde, clayde_image);
                x_clayde_center = x_clayde + 8, y_clayde_center = y_clayde + 8;
            }
            if(is_afraid_mode){
                iShowImage(x_blinky, y_blinky, ghost_afraid[afraid_idx]);
                iShowImage(x_pinky, y_pinky, ghost_afraid[afraid_idx]);
                iShowImage(x_inky, y_inky, ghost_afraid[afraid_idx]);
                iShowImage(x_clayde, y_clayde, ghost_afraid[afraid_idx]);
                afraid_idx++;
                afraid_idx%=2;
            }

            if(is_healing_mode){
                iShowImage(x_blinky, y_blinky, ghost_healing[healing_idx]);
                iShowImage(x_pinky, y_pinky, ghost_healing[healing_idx]);
                iShowImage(x_inky, y_inky, ghost_healing[healing_idx]);
                iShowImage(x_clayde, y_clayde, ghost_healing[healing_idx]);
                healing_idx++;
                healing_idx%=4;
            }

            if(is_blinky_eaten){
                iShowImage(x_blinky, y_blinky, ghost_dead_right);
                x_blinky_center = x_blinky + 8, y_blinky_center = y_blinky + 8;
                x_target_blinky = 303;
                y_target_blinky = 217.5;
                if(x_blinky_center == x_target_blinky && abs(y_blinky_center - y_target_blinky) <= 5){
                    is_blinky_eaten = 0;
                }
            }
            if(is_pinky_eaten){
                iShowImage(x_pinky, y_pinky, ghost_dead_right);
                x_pinky_center = x_pinky + 8, y_pinky_center = y_pinky + 8;
                x_target_pinky = 303;
                y_target_pinky = 217.5;
                if(x_pinky_center == x_target_pinky && abs(y_pinky_center - y_target_pinky) <= 5){
                    is_pinky_eaten = 0;
                }
            }
            if(is_inky_eaten){
                iShowImage(x_inky, y_inky, ghost_dead_right);
                x_inky_center = x_inky + 8, y_inky_center = y_inky + 8;
                x_target_inky = 303;
                y_target_inky = 217.5;
                if(x_inky_center == x_target_inky && abs(y_inky_center - y_target_inky) <= 5){
                    is_inky_eaten = 0;
                }
            }
            if(is_clayde_eaten){
                iShowImage(x_clayde, y_clayde, ghost_dead_right);
                x_clayde_center = x_clayde + 8, y_clayde_center = y_clayde + 8;
                x_target_clayde = 303;
                y_target_clayde = 217.5;
                //printf
                if(x_clayde_center == x_target_clayde && abs(y_clayde_center - y_target_clayde) <= 5){
                    is_clayde_eaten = 0;
                }
            }
            if(blink_idx >= 0 && blink_idx <= 4){
                iSetColor(0,0,0);
                iFilledCircle(center_x[random_index], center_y[random_index], radii[random_index]);
            }
            blink_idx++;
            blink_idx %= 10;
            pacman_movement();
            chase_target(x_target_blinky, y_target_blinky, &x_blinky, &y_blinky, &x_blinky_center, &y_blinky_center, 
                        &is_blinky_moving_left, &is_blinky_moving_right, &is_blinky_moving_up, &is_blinky_moving_down, "blinky");
            blinky_movement();
            chase_target(x_target_pinky, y_target_pinky, &x_pinky, &y_pinky, &x_pinky_center, &y_pinky_center, 
                        &is_pinky_moving_left, &is_pinky_moving_right, &is_pinky_moving_up, &is_pinky_moving_down, "pinky");
            pinky_movement();
            chase_target(x_target_inky, y_target_inky, &x_inky, &y_inky, &x_inky_center, &y_inky_center,
                        &is_inky_moving_left, &is_inky_moving_right, &is_inky_moving_up, &is_inky_moving_down, "inky");
            inky_movement();
            chase_target(x_target_clayde, y_target_clayde, &x_clayde, &y_clayde, &x_clayde_center, &y_clayde_center,
                        &is_clayde_moving_left, &is_clayde_moving_right, &is_clayde_moving_up, &is_clayde_moving_down, "clayde");
            clayde_movement();
            if (is_pacman_dying) {
                //iClear();
                if (strcmp(pacman_dying_direction, "left") == 0)
                    pacman_image = pacman_dying_left[pacman_dying_frame];
                else if (strcmp(pacman_dying_direction, "right") == 0)
                    pacman_image = pacman_dying_right[pacman_dying_frame];
                else if (strcmp(pacman_dying_direction, "up") == 0)
                    pacman_image = pacman_dying_up[pacman_dying_frame];
                else if (strcmp(pacman_dying_direction, "down") == 0)
                    pacman_image = pacman_dying_down[pacman_dying_frame];
                Sleep(100); // Adjust the speed of dying animation
                pacman_dying_frame++;
                if (pacman_dying_frame >= 11) {
                    is_pacman_dying = false;
                    pacman_image = pacman_right[2]; // Reset to default image after dying
                    initialize_pacman_position();
                }
            }
            if(is_game_over){
                if(pacman_score > highscore){
                    highscore = pacman_score;
                    writeHighScore("highscore.txt", highscore);
                }
                if(pacman_score > min_score){
                    add_score_to_leaderboard("leaderboard.txt");
                }
                //iText(265, 182, "GAME OVER", GLUT_BITMAP_TIMES_ROMAN_24);
                page_number = 5; // Game Over page
            }
            for(int i = 0;i < pacman_lives;i++){
                //printf("level: %d\n", level);
                iShowImage((i+1)*20+120, 20, "pac_asset/left/tile000.png");
            }
        }
        
    }
    if(page_number == 3){
        iClear();
        iSetColor(255, 215, 0);
        iText(200, 350, "ABOUT THE GAME", GLUT_BITMAP_TIMES_ROMAN_24);
        iText(15, 300, "This is a simple Pacman game made using C programming language", GLUT_BITMAP_HELVETICA_18);
        iText(15, 270, "The game features Pacman, Blinky, Pinky, Inky, and Clayde.", GLUT_BITMAP_HELVETICA_18);
        iText(15, 180+60, "The game has different modes: Chase, Scatter, and Frightened.", GLUT_BITMAP_HELVETICA_18);
        iText(15, 150+60, "In Chase mode, the ghosts chase Pacman.", GLUT_BITMAP_HELVETICA_18);
        iText(15, 120+60, "In Scatter mode, the ghosts move randomly.", GLUT_BITMAP_HELVETICA_18);
        iText(15, 90+60, "In Frightened mode, the ghosts turn blue and can be eaten by Pacman.", GLUT_BITMAP_HELVETICA_18);
        iText(15, 60+60, "The game ends when a ghost eats Pacman or all gems are collected.", GLUT_BITMAP_HELVETICA_18);
    }
    if(page_number == 4){
        // Leaderboard page
        iClear();
        show_leaderboard();
    }
    //printf("MInimum score: %d\n", min_score);
    if(page_number == 5){
        iClear();
        //iShowImage(220,380,"pacman_asset/image/inovative/logo/pacman-logo.png");
        iSetColor(255, 0, 0);
        iShowImage(150,40,maze[idx]);
        idx++;
        idx%=3;
        Sleep(100);
        if(idx%2==0){
            iText(265, 182, "GAME OVER!", GLUT_BITMAP_9_BY_15);
            Sleep(100);
        }
        iShowImage(220,380,"pacman_asset/image/inovative/logo/pacman-logo.png");
        iSetColor(255, 215, 0);
        char scoreText[32];
        sprintf(scoreText, "SCORE : %d", pacman_score);
        iText(50, 390, scoreText, GLUT_BITMAP_HELVETICA_18);
        char highscoreText[32];
        sprintf(highscoreText, "HIGH SCORE : %d", highscore);
        iText(400, 390, highscoreText,GLUT_BITMAP_HELVETICA_18);
    }
    if(page_number == 6){ // input name page
        iClear();
        iShowImage(220,380,"pacman_asset/image/inovative/logo/pacman-logo.png");
        iSetColor(255, 215, 0);
        iText(120, 200, "Enter your name: ", GLUT_BITMAP_TIMES_ROMAN_24);
        iRectangle(300, 180, 200, 50);
        iText(310, 202, player_name, GLUT_BITMAP_9_BY_15);
        if(strlen(player_name) == 0){
            iText(310, 202, "Type your name here", GLUT_BITMAP_9_BY_15);
        }
    }
    if(is_sound_on){
        iShowImage(10, 10, "pac_asset/sound/soundon.png");
    }
    else{
        iShowImage(10, 10, "pac_asset/sound/soundoff.png");
    }
    if(page_number == game_page || page_number == input_name_page || page_number == about_page || page_number == leaderboard_page || page_number == game_over_page)
        iShowImage(10, 378, "pac_asset/menuicon/menu.png");
      
}
/*
function iMouseMove() is called when the user moves the mouse.
(mx, my) is the position where the mouse pointer is.
*/
void iMouseMove(int mx, int my)
{
    // place your codes here
   // printf("x = %d, y = %d\n", mx, my);
    if(page_number == 1){
        if(mx >= 180 && mx <= 430 && my >= 75 && my <= 125){
            is_mouse_on_about_button = true;
        }
        else if(mx >= 180 && mx <= 430 && my >= 150 && my <= 200){
            is_mouse_on_leaderboard_button = true; 
        }
        else if(mx >= 180 && mx <= 430 && my >= 225 && my <= 275){
            is_mouse_on_play_button = true;
        }
        else if(mx >= 250 && mx <= 266 && my >= 300 && my <= 316){
            is_mouse_on_pacman = true;
        }
        else if(mx >= 300 && mx <= 316 && my >= 300 && my <= 316){
            is_mouse_on_blinky = true;
        }
        else if(mx >= 320 && mx <= 336 && my >= 300 && my <= 316){
            is_mouse_on_pinky = true;
        }
        else if(mx >= 340 && mx <= 356 && my >= 300 && my <= 316){
            is_mouse_on_inky = true;
        }
        else if(mx >= 360 && mx <= 376 && my >= 300 && my <= 316){
            is_mouse_on_clayde = true;
        }
        else{
            is_mouse_on_about_button = false;
            is_mouse_on_leaderboard_button = false;
            is_mouse_on_play_button = false;
            is_mouse_on_pacman = false;
            is_mouse_on_blinky = false;
            is_mouse_on_pinky = false;
            is_mouse_on_inky = false;
            is_mouse_on_clayde = false;
        }
    }
}

/*
function iMouseDrag() is called when the user presses and drags the mouse.
(mx, my) is the position where the mouse pointer is.
*/
void iMouseDrag(int mx, int my)
{
    // place your codes here
}

/*
function iMouse() is called when the user presses/releases the mouse.
(mx, my) is the position where the mouse pointer is.
*/
void iMouse(int button, int state, int mx, int my)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        if(mx >= 10 && mx <= 46 && my >= 10 && my <= 46){
            is_sound_on = !is_sound_on;
            if(is_sound_on){
                iResumeSound(channel_0);
            }
            else{
                iPauseSound(channel_0);
            }
        }
        if(page_number == 2 || page_number == 6 || page_number == 3 || page_number == 4 || page_number == 5){
            if(mx >= 10 && mx <= 46 && my >= 378 && my <= 414){
                page_number = 1; // Go back to main menu
            }
        }
        if(page_number == 0) page_number = 1;
        else if(page_number == 1){
            if(mx >= 180 && mx <= 430 && my >= 75 && my <= 125){
                printf("About page clicked\n");
                page_number = about_page; // About page
            }
            else if(mx >= 180 && mx <= 430 && my >= 150 && my <= 200){
                printf("Leaderboard page clicked\n");
                page_number = leaderboard_page; // Leaderboard page
            }
            else if(mx >= 180 && mx <= 430 && my >= 225 && my <= 275){
                printf("Play page clicked\n");
                page_number = input_name_page; // name input page
                load_counter = 0;
                load_idx = 0;
                x_pacman_loading=250;
                load_r[0] = 5;
                load_r[1] = 5;
                load_r[2] = 5;
                // initialize_pacman_position();
                // initialize_ghosts_position();
            }
        }
        else if(page_number == 2){
            // place your codes here
        }
        // place your codes here
    }
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
    {
        // place your codes here
    }
}

/*
function iMouseWheel() is called when the user scrolls the mouse wheel.
dir = 1 for up, -1 for down.
*/
void iMouseWheel(int dir, int mx, int my)
{
    // place your code here
}

/*
function iKeyboard() is called whenever the user hits a key in keyboard.
key - holds the ASCII value of the key pressed.
*/
void iKeyboard(unsigned char key)
{
    if(key == 27) // Escape key
    {
        exit(0);
    }
    if(page_number == start_page){
        switch (key)
        {
        case 'p':
            page_number = 1;
            break; 
        case 'e':
            exit(0);
            break;
        default:
            break;
        }
    }
    else if(page_number == input_name_page){
        int len = strlen(player_name);
        if(key == '\r' || key == '\n') { // Enter key
            page_number = game_page; // Go to play page
        } else if(key == '\b' && len > 0) { // Backspace
            player_name[len-1] = '\0';
        } else if(len < NAME_LEN-1 && ((key > 32 && key <= 126))) { // Printable chars
            player_name[len] = key;
            player_name[len+1] = '\0';
        }
    }
    
}

/*
function iSpecialKeyboard() is called whenver user hits special keys likefunction
keys, home, end, pg up, pg down, arraows etc. you have to use
appropriate constants to detect them. A list is:
GLUT_KEY_F1, GLUT_KEY_F2, GLUT_KEY_F3, GLUT_KEY_F4, GLUT_KEY_F5, GLUT_KEY_F6,
GLUT_KEY_F7, GLUT_KEY_F8, GLUT_KEY_F9, GLUT_KEY_F10, GLUT_KEY_F11,
GLUT_KEY_F12, GLUT_KEY_LEFT, GLUT_KEY_UP, GLUT_KEY_RIGHT, GLUT_KEY_DOWN,
GLUT_KEY_PAGE_UP, GLUT_KEY_PAGE_DOWN, GLUT_KEY_HOME, GLUT_KEY_END,
GLUT_KEY_INSERT */
void iSpecialKeyboard(unsigned char key)
{
    switch (key)
    {
    case GLUT_KEY_END:
        // do something
        exit(0);
        break;
    // place your codes for other keys here
    case GLUT_KEY_LEFT:
        if(is_point_available(&x_pacman, &y_pacman, &x_pacman_center, &y_pacman_center, 1, 0, 0, 0)){
            set_direction(1, 0, 0, 0, "pacman");
        }
        break;
    case GLUT_KEY_RIGHT:
        if(is_point_available(&x_pacman, &y_pacman, &x_pacman_center, &y_pacman_center, 0, 1, 0, 0)){
            set_direction(0, 1, 0, 0, "pacman");
        }
        break;
    case GLUT_KEY_UP:
        if(is_point_available(&x_pacman, &y_pacman, &x_pacman_center, &y_pacman_center, 0, 0, 1, 0)){
            set_direction(0, 0, 1, 0, "pacman");
        }
        break;
    case GLUT_KEY_DOWN:
        if(is_point_available(&x_pacman, &y_pacman, &x_pacman_center, &y_pacman_center, 0, 0, 0, 1)){
            set_direction(0, 0, 0, 1, "pacman");
        }
        break;
    default:
        break;
    }
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    read_leaderboard("leaderboard.txt");
    highscore = read_highscore("highscore.txt");
//     place your own initialization codes here.
     iInitializeSound();
    channel_0 = iPlaySound("pacman_asset/sound/pacman_beginning.wav", true, 1000);
    iSetTimer(1000, counter);
    random_index = rand() % 259;
    while(/*random_index == 6 || random_index == 167 || */ radii[random_index]==0){
        random_index = rand() % 259;
    }
    radii[random_index] = 6;
    special_point_count++;
    populate_gem_images();
    populate_pacman_images();
    populate_ghost_images();
    iInitialize(600, 420, "PAC-MAN");
    return 0;
}