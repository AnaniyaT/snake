#include <stdlib.h>
#include <stdio.h>
#include <ncurses.h>
#include "constants.h"
#include "snake.h"
#include "linked_list.h"
#include "shapes.h"

struct Snake *create_snake(struct Position *start_pos) {
    struct Snake *snake = malloc(sizeof(struct Snake));
    snake->body = ll_create();
    snake->direction = S_RIGHT; // Default direction
    ll_insert_head(snake->body, pos_to_int(start_pos));

    return snake;
}

void free_snake(struct Snake *snake) {
    ll_destroy(snake->body);
    free(snake);
}

void next_head_position(struct Snake *snake, struct Position *head_pos) {
    int_to_pos(*ll_get(snake->body, 0), head_pos);
    switch (snake->direction) {
        case S_UP:
            head_pos->y--;
            break;
        case S_DOWN:
            head_pos->y++;
            break;
        case S_LEFT:
            head_pos->x--;
            break;
        case S_RIGHT:
            head_pos->x++;
            break;
        default:
            break;
    }
}

void move_snake(struct Snake *snake) {
    struct Position head_pos;
    next_head_position(snake, &head_pos);

    int n_y = head_pos.y;
    int n_x = head_pos.x;

    int i = 0;
    while (ll_get(snake->body, i) != NULL) {
        struct Position pos;
        int_to_pos(*ll_get(snake->body, i), &pos);
        struct Position new_pos = { n_y, n_x };
        ll_update_at(snake->body, pos_to_int(&new_pos), i);
        n_y = pos.y;
        n_x = pos.x;
        i++;
    }
}

void change_snake_direction(struct Snake *snake, int new_direction) {
    if ((snake->direction == S_UP && new_direction != S_DOWN) ||
        (snake->direction == S_DOWN && new_direction != S_UP) ||
        (snake->direction == S_LEFT && new_direction != S_RIGHT) ||
        (snake->direction == S_RIGHT && new_direction != S_LEFT)) {
        snake->direction = new_direction;
    }
}

void grow_snake(struct Snake *snake) {
    struct Position head_pos;
    next_head_position(snake, &head_pos);
    ll_insert_at(snake->body, pos_to_int(&head_pos), 0);
}

void paint_snake(struct Snake *snake, struct Rectangle *rect) {
    int i = 0;
    while (ll_get(snake->body, i) != NULL) {
        struct Position pos;
        int_to_pos(*ll_get(snake->body, i), &pos);
        paint_block_in_rect(&pos, rect);
        i++;
    }
}

int snake_head_collision(struct Snake *snake, struct Position *pos) {
    struct Position head_pos;
    int_to_pos(*ll_get(snake->body, 0), &head_pos);
    
    return (head_pos.y == pos->y && head_pos.x == pos->x);
}

int snake_self_collision(struct Snake *snake) {
    struct Position head_pos;
    int_to_pos(*ll_get(snake->body, 0), &head_pos);
    
    for (int i = 1; ll_get(snake->body, i) != NULL; i++) {
        struct Position segment_pos;
        int_to_pos(*ll_get(snake->body, i), &segment_pos);
        
        if (head_pos.y == segment_pos.y && head_pos.x == segment_pos.x) {
            return 1; // Collision detected
        }
    }
    
    return 0; // No collision
}

int snake_body_collision(struct Snake *snake, struct Position *pos) {
    for (int i = 1; ll_get(snake->body, i) != NULL; i++) {
        struct Position segment_pos;
        int_to_pos(*ll_get(snake->body, i), &segment_pos);
        
        if (segment_pos.y == pos->y && segment_pos.x == pos->x) {
            return 1; // Collision detected
        }
    }
    
    return 0; // No collision
}

int snake_out_of_bounds(struct Snake *snake, struct Rectangle *play_area) {
    struct Position head_pos;
    int_to_pos(*ll_get(snake->body, 0), &head_pos);
    
    return (head_pos.y < 0 || head_pos.y >= play_area->height - 2 ||
            head_pos.x < 0 || head_pos.x >= play_area->width - 1);
}
