#include <ncurses.h>
#include <stdlib.h>
#include <stdio.h>
#include <locale.h>
#include <wchar.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>
#include "shapes.h"
#include "game.h"
#include "snake.h"
#include "linked_list.h"
#include "constants.h"

int main() {
    int ch;

    setlocale(LC_ALL, "");

    // Start ncurses mode
    initscr();
    nodelay(stdscr, TRUE); // Non-blocking input
    cbreak();               // Disable line buffering
    noecho();               // Don’t echo pressed keys
    keypad(stdscr, TRUE);   // Enable arrow keys and F1, F2, etc.
    curs_set(0);            // Hide cursor
    refresh();

    struct Position *start_pos = create_position(4, 5);
    struct Game *game = create_game(start_pos, 30, 70, 4.0);
    spawn_food(game);

    int running = 1;
    const double FRAME_TIME = 1.0 / 16.0; // 16 FPS

    clock_t last_time = clock();

    while (running) {
        ch = getch();

        // handle input and update
        if (ch != ERR) {
            handle_game_input(game, ch);
        }
        update_game(game);

        // render
        erase();
        printw("\n      Press 'q' to quit. Use arrow keys to move. Space to pause/resume.");
        printw("\n      Score: %d", game->score);
        if (game->score >= 200) {
            printw(" (You are a long boiiii!)");
        } else if (game->score >= 100) {
            printw(" (You are a pro!)");
        } else if (game->score >= 50) {
            printw(" (Nice!)");
        } else if (game->score >= 20) {
            printw(" (Keep going!)");
        }
        printw("\n      Game state: ");
        if (game->state == PLAYING) {
            printw("PLAYING");
        } else if (game->state == PAUSED) {
            printw("PAUSED");
        } else if (game->state == GAME_OVER) {
            printw("GAME OVER :( Press SPACE to restart");
        }
        printw("\n");
        paint_rect(game->play_area);
        paint_game(game);
        wnoutrefresh(stdscr);
        doupdate();

        // frame rate control
        clock_t current_time = clock();
        double elapsed_time = (double)(current_time - last_time) / CLOCKS_PER_SEC;
        if (elapsed_time < FRAME_TIME) {
            usleep((FRAME_TIME - elapsed_time) * 1000000);
        }
        last_time = current_time;

        // quit
        if (ch == 'q') {
            running = 0;
        }
    }

    endwin();
    return 0;
}
