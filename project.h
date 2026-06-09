#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "sense.h"

#define COLOR_BLACK 0x0000
#define COLOR_WHITE 0xFFFF
#define COLOR_RED   0xF800
#define COLOR_GREEN 0x07E0
#define COLOR_BLUE  0x001F

typedef struct {
    int x;
    int y;
} Marble;

typedef struct {
    int map[8][8];
    int goal_x;
    int goal_y;
} Maze;


// input.c
void process_input(Marble *marble, Maze *maze, pi_i2c_t *i2c_dev);
void check_secondary_input(int *running, pi_joystick_t *joy_dev);

// output.c
int init_display(void);
void close_display(void);
void clear_display(void);
void draw_game(Marble *marble, Maze *maze);
void display_victory(void);

// main.c
void init_game(Marble *marble, Maze *maze);
void update_game(Marble *marble, Maze *maze, int *running, int *won);
