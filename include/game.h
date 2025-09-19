#ifndef GAME_H
#define GAME_H

#include <time.h>
#include "shapes.h"

struct Game {
    struct Snake *snake;
    struct Rectangle *play_area;
    struct Position *food_pos; // Position of food
    int score;
    float speed;
    clock_t last_move_time;
    int state; // Game state: PLAYING, PAUSED, GAME_OVER
};

struct Game *create_game(struct Position *start_pos, int height, int width, float speed);

void free_game(struct Game *game);

void spawn_food(struct Game *game);

void paint_food(struct Game *game);

void handle_game_input(struct Game *game, int ch);

void update_game(struct Game *game);

void paint_game(struct Game *game);

#endif // GAME_H