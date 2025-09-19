#ifndef SNAKE_H
#define SNAKE_H

#include "shapes.h"

struct Snake {
    struct LinkedList *body; // Linked list of body segments
    int direction; // Current direction of the snake
};

struct Snake *create_snake(struct Position *start_pos);

void free_snake(struct Snake *snake);

void move_snake(struct Snake *snake);

void change_snake_direction(struct Snake *snake, int new_direction);

void grow_snake(struct Snake *snake);

void paint_snake(struct Snake *snake, struct Rectangle *rect);

int snake_head_collision(struct Snake *snake, struct Position *pos);

int snake_self_collision(struct Snake *snake);

int snake_body_collision(struct Snake *snake, struct Position *pos);

int snake_out_of_bounds(struct Snake *snake, struct Rectangle *play_area);

#endif