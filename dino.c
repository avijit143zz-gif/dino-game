/*
 * Dino Runner - a terminal clone of the Chrome offline dino game.
 * Controls: SPACE or UP arrow = jump, 'q' = quit.
 * Compile:  gcc dino.c -o dino -lncurses
 * Run:      ./dino
 */

#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define GROUND_OFFSET 3     /* lines from bottom where the ground sits */
#define DINO_COL 5          /* fixed screen column of the dino */
#define JUMP_HEIGHT 6       /* how high the dino jumps, in rows */
#define MAX_OBSTACLES 5

typedef struct {
    int x;
    int active;
    int height;   /* 1 = normal cactus, 2 = tall cactus/bird */
} Obstacle;

int main(void) {
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    srand(time(NULL));

    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    int ground_y = rows - GROUND_OFFSET;

    /* Dino state */
    int dino_row = ground_y - 1;   /* row the dino occupies (top of sprite) */
    int dino_y_offset = 0;         /* how far above ground level, 0 = grounded */
    int vel = 0;
    int jumping = 0;

    Obstacle obstacles[MAX_OBSTACLES];
    for (int i = 0; i < MAX_OBSTACLES; i++) obstacles[i].active = 0;

    int score = 0;
    int frame = 0;
    int speed_delay = 60000; /* microseconds per frame, decreases over time */
    int game_over = 0;
    int spawn_cooldown = 20;

    while (1) {
        int ch = getch();
        if (ch == 'q') break;
        if ((ch == ' ' || ch == KEY_UP) && !jumping && !game_over) {
            jumping = 1;
            vel = -2; /* initial upward velocity */
        }
        if (ch == 'r' && game_over) {
            /* restart */
            for (int i = 0; i < MAX_OBSTACLES; i++) obstacles[i].active = 0;
            score = 0;
            frame = 0;
            speed_delay = 60000;
            game_over = 0;
            dino_y_offset = 0;
            vel = 0;
            jumping = 0;
            spawn_cooldown = 20;
        }

        if (!game_over) {
            /* --- physics for jump --- */
            if (jumping) {
                dino_y_offset -= vel;
                vel += 1; /* gravity */
                if (dino_y_offset <= 0) {
                    dino_y_offset = 0;
                    jumping = 0;
                    vel = 0;
                }
                if (dino_y_offset > JUMP_HEIGHT) dino_y_offset = JUMP_HEIGHT;
            }

            /* --- spawn obstacles --- */
            spawn_cooldown--;
            if (spawn_cooldown <= 0) {
                for (int i = 0; i < MAX_OBSTACLES; i++) {
                    if (!obstacles[i].active) {
                        obstacles[i].active = 1;
                        obstacles[i].x = cols - 1;
                        obstacles[i].height = (rand() % 4 == 0) ? 2 : 1;
                        break;
                    }
                }
                spawn_cooldown = 15 + rand() % 25;
            }

            /* --- move obstacles & check collision --- */
            for (int i = 0; i < MAX_OBSTACLES; i++) {
                if (!obstacles[i].active) continue;
                obstacles[i].x--;
                if (obstacles[i].x < 0) {
                    obstacles[i].active = 0;
                    continue;
                }
                /* collision: obstacle at dino column, dino not high enough */
                if (obstacles[i].x == DINO_COL) {
                    int needed_clearance = obstacles[i].height;
                    if (dino_y_offset < needed_clearance) {
                        game_over = 1;
                    }
                }
            }

            score++;
            frame++;
            if (frame % 150 == 0 && speed_delay > 20000) {
                speed_delay -= 3000; /* speed up over time */
            }
        }

        /* --- draw --- */
        erase();

        /* ground line */
        for (int x = 0; x < cols; x++) {
            mvaddch(ground_y, x, '_');
        }

        /* dino */
        int dy = dino_row - dino_y_offset;
        if (dy >= 0) {
            mvaddstr(dy, DINO_COL, jumping ? "o" : "O");
            mvaddch(dy + 1, DINO_COL, '|');
            if (!jumping) {
                /* little running leg flicker */
                mvaddch(dy + 1, DINO_COL + ((frame / 5) % 2), '/');
            }
        }

        /* obstacles */
        for (int i = 0; i < MAX_OBSTACLES; i++) {
            if (!obstacles[i].active) continue;
            if (obstacles[i].height == 2) {
                mvaddch(ground_y - 2, obstacles[i].x, '^');
                mvaddch(ground_y - 1, obstacles[i].x, '|');
            } else {
                mvaddch(ground_y - 1, obstacles[i].x, 'Y');
            }
        }

        /* score */
        mvprintw(0, 0, "Score: %d", score / 5);

        if (game_over) {
            const char *msg = "GAME OVER - press 'r' to restart, 'q' to quit";
            mvaddstr(rows / 2, (cols - (int)strlen(msg)) / 2, msg);
        }

        refresh();
        if (!game_over) {
            napms(speed_delay / 1000);
        } else {
            napms(50);
        }
    }

    endwin();
    return 0;
}
