#include "project.h"


pi_framebuffer_t *fb = NULL;
sense_fb_bitmap_t *bm = NULL;

int init_display(void) {
    if (fb != NULL) {
        return 1;
    }

    fb = getFrameBuffer();
    if (fb == NULL) {
        return 0;
    }

    bm = fb->bitmap;
    return 1;
}

void close_display(void){
	if (fb){
		clearFrameBuffer(fb, 0);
		freeFrameBuffer(fb);
		fb = NULL;
		bm = NULL;
	}

}
void clear_display(void) {
	if (fb){
	clearFrameBuffer(fb, COLOR_BLACK);
	}
}

void draw_pixel(int x, int y, uint16_t color) {
    if (bm != NULL && x >= 0 && x < 8 && y >= 0 && y < 8) {
        bm->pixel[y][x] = color; 
    }
}

void draw_game(Marble *marble, Maze *maze) {
	if (fb == NULL) return;
	clear_display();

    // Drawing the maze
    for (int x = 0; x < 8; x++) {
        for (int y = 0; y < 8; y++) {
            if (maze->map[y][x] == 1) {
                draw_pixel(x, y, COLOR_BLUE); //Blue hue 
            }
        }
    }

    // Green Goal
    draw_pixel(maze->goal_x, maze->goal_y, COLOR_GREEN);

    // Marble Marbe
   draw_pixel(marble->x, marble->y, COLOR_WHITE);
}

void display_victory(void) {
    	if (fb == NULL) return;
	clear_display();

    // Green Checkmark if you win :)
    draw_pixel(1, 4, COLOR_GREEN);
    draw_pixel(2, 5, COLOR_GREEN);
    draw_pixel(3, 6, COLOR_GREEN);
    draw_pixel(4, 5, COLOR_GREEN);
    draw_pixel(5, 4, COLOR_GREEN);
    draw_pixel(6, 3, COLOR_GREEN);
    draw_pixel(7, 2, COLOR_GREEN);
}
