#include "project.h"


void init_game(Marble *marble, Maze *maze) {
    // Start top-left
    marble->x = 1;
    marble->y = 1;

    // Goal at bottom-right
    maze->goal_x = 6;
    maze->goal_y = 6;

    //1 is a wall and 0 is the path the player must take
    int initial_map[8][8] = {
        {1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1, 0, 0, 1},
        {1, 0, 1, 0, 1, 0, 1, 1},
        {1, 0, 1, 0, 0, 0, 0, 1},
        {1, 0, 1, 1, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 1, 0, 1},
        {1, 1, 1, 1, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1}
    };

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            maze->map[i][j] = initial_map[i][j];
        }
    }
}

void update_game(Marble *marble, Maze *maze, int *running, int *won) {
    if (marble->x == maze->goal_x && marble->y == maze->goal_y) {
        *won = 1;
        *running = 0;
    }
}

int main(void) {
    Marble marble;
    Maze maze;
    int running = 1;
    int won = 0;

    pi_joystick_t *joy_dev = getJoystickDevice();
    if (joy_dev == NULL) {
        printf("ERROR: Joystick failed to initialize.\n");
        return 1;
    }

    pi_i2c_t *i2c_dev = geti2cDevice(); 
    if (i2c_dev == NULL) {
        printf("ERROR: I2C/Gyro failed to initialize.\n");
        return 1;
    }
    configureAccelGyro(i2c_dev); 

    if (init_display() == 0) {
        printf("ERROR: Framebuffer (LEDs) failed to initialize.\n");
        return 1;
    }



    init_game(&marble, &maze);
    printf("Tilt the board to move!\n");

    // LOOP
    while (running) {
        process_input(&marble, &maze, i2c_dev);
        check_secondary_input(&running, joy_dev);

        // Checking
        update_game(&marble, &maze, &running, &won);


        if (running) {
            draw_game(&marble, &maze);
        }

        // Smooth movement
        usleep(150000);
    }

	close_display();
	freeJoystick(joy_dev);
    return 0;
}
