#include "project.h"

int *game_running_state = NULL;

void joystick_handler(unsigned int code){
	if (game_running_state != NULL){
		*game_running_state = 0;
	}
}

void check_secondary_input(int *running, pi_joystick_t *joy_dev) {
    game_running_state = running;


    pollJoystick(joy_dev, joystick_handler, 0);
}

void process_input(Marble *marble, Maze *maze, pi_i2c_t *i2c_dev) {
    coordinate_t accel;
    getAccelData(i2c_dev, &accel);

    int next_x = marble->x;
    int next_y = marble->y;

    if (accel.x > 0.2) next_x -= 1;      // Tilt Left
    else if (accel.x < -0.2) next_x += 1; // Tilt Right

    if (accel.y > 0.2) next_y -= 1;      // Tilt Down
    else if (accel.y < -0.2) next_y += 1; // Tilt Up

    // wall collision check
    if (maze->map[marble->y][next_x] == 0) {
        marble->x = next_x;
    }
    
    if (maze->map[next_y][marble->x] == 0) {
        marble->y = next_y;
    }
}



