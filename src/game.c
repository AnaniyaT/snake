#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>
#include <ncurses.h>
#include "snake.h"
#include "shapes.h"
#include "game.h"
#include "constants.h"


struct Game *create_game(struct Position *start_pos, int height, int width, float speed) {
    struct Game *game = malloc(sizeof(struct Game));
    if (game == NULL) {
        perror("Failed to allocate memory for game");
        exit(EXIT_FAILURE);
    }
    
    game->snake = create_snake(start_pos);
    game->play_area = create_rectangle(start_pos, height, width);
    game->speed = speed;
    game->score = 0;
    game->last_move_time = clock();
    game->food_pos = create_position(0, 0);
    game->state = PAUSED;

    return game;
}

void free_game(struct Game *game) {
    if (game != NULL) {
        free_snake(game->snake);
        free_rectangle(game->play_area);
        free(game->food_pos);
        free(game);
    }
}

int check_food_validity(struct Snake *snake, struct Position *food_pos) {
    if (snake_head_collision(snake, food_pos) || snake_body_collision(snake, food_pos)) {
        return 0; // Food position is invalid
    }
    return 1;
}

void spawn_food(struct Game *game) {
    int y, x;

    y = rand() % (game->play_area->height - 3) + 1; // borders and shit
    x = rand() % (game->play_area->width - 2) + 1;
    game->food_pos->y = y;
    game->food_pos->x = x;
    if (!check_food_validity(game->snake, game->food_pos)) {
        spawn_food(game); // Retry if the food position is invalid
    }
}

void paint_food(struct Game *game) {
    if (game->food_pos != NULL) {
        paint_block_in_rect(game->food_pos, game->play_area);
    }
}

void toggle_play(struct Game *game) {
    if (game->state == PLAYING) {
        game->state = PAUSED;
    } else if (game->state == PAUSED) {
        game->state = PLAYING;
    } else if (game->state == GAME_OVER) {
        start_new_game(game);
    }
}

void start_new_game(struct Game *game) {
    free_snake(game->snake);
    game->snake = create_snake(create_position(game->play_area->y + game->play_area->height / 2,
                                               game->play_area->x + game->play_area->width / 2));
    game->score = 0;
    game->state = PLAYING;
    spawn_food(game);
}

void handle_game_input(struct Game *game, int ch) {
    switch (ch) {
        case KEY_UP:
            change_snake_direction(game->snake, S_UP);
            break;
        case KEY_DOWN:
            change_snake_direction(game->snake, S_DOWN);
            break;
        case KEY_LEFT:
            change_snake_direction(game->snake, S_LEFT);
            break;
        case KEY_RIGHT:
            change_snake_direction(game->snake, S_RIGHT);
            break;
        case ' ':
            toggle_play(game);
            break;
        default:
            break;
    }
}

void update_game(struct Game *game) {
    clock_t current_time = clock();
    double elapsed_time_seconds = (double)(current_time - game->last_move_time) / CLOCKS_PER_SEC;

    if (elapsed_time_seconds >= (0.001) / game->speed && game->state == PLAYING) {
        move_snake(game->snake);
        game->last_move_time = current_time;
    }

    if (snake_head_collision(game->snake, game->food_pos)) {
        grow_snake(game->snake);
        game->score++;
        spawn_food(game); // Spawn new food after eating
    }
    if (snake_self_collision(game->snake) || snake_out_of_bounds(game->snake, game->play_area)) {
        game->state = GAME_OVER;
    }
}

void paint_game(struct Game *game) {
    paint_rect(game->play_area);
    paint_snake(game->snake, game->play_area);
    paint_food(game);
}
