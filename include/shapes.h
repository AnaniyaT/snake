#ifndef SHAPES_H
#define SHAPES_H

struct Rectangle {
    int y;
    int x;
    int height;
    int width;
};

struct Position {
    int y;
    int x;
};

struct Rectangle *create_rectangle(struct Position *pos, int height, int width);

void free_rectangle(struct Rectangle *rect);

struct Position *create_position(int y, int x);

void free_position(struct Position *pos);

int pos_to_int(struct Position *pos);

struct Position *int_to_pos(int value, struct Position *pos);

void paint_at_pos(struct Position *pos, char ch);

void paint_block(struct Position *pos);

void paint_rect(struct Rectangle *rect);

void paint_block_in_rect(struct Position *pos, struct Rectangle *rect);

#endif // SHAPES_H