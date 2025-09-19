
#include <stdlib.h>
#include <stdio.h>
#include <curses.h>
#include "shapes.h"

struct Rectangle *create_rectangle(struct Position *pos, int height, int width) {
    struct Rectangle *rect = malloc(sizeof(struct Rectangle));
    if (rect == NULL) {
        perror("Failed to allocate memory for rectangle");
        exit(EXIT_FAILURE);
    }
    rect->y = pos->y;
    rect->x = pos->x;
    rect->height = height;
    rect->width = width;
    return rect;
}

void free_rectangle(struct Rectangle *rect) {
    if (rect != NULL) {
        free(rect);
    }
}

struct Position *create_position(int y, int x) {
    struct Position *pos = malloc(sizeof(struct Position));
    if (pos == NULL) {
        perror("Failed to allocate memory for position");
        exit(EXIT_FAILURE);
    }
    pos->y = y;
    pos->x = x;
    return pos;
}

void free_position(struct Position *pos) {
    if (pos != NULL) {
        free(pos);
    }
}

int pos_to_int(struct Position *pos) {
    int result = 0;
    result |= pos->y;
    result <<= 16;
    result |= pos->x;
    return result;
}

struct Position *int_to_pos(int value, struct Position *pos) {
    if (pos == NULL) {
        perror("Null pointer passed to int_to_pos");
        exit(EXIT_FAILURE);
    }
    pos->y = value >> 16;
    pos->x = value & 0xFFFF;
    return pos;
}

void paint_at_pos(struct Position *pos, char ch) {
    int prev_y, prev_x;
    getyx(stdscr, prev_y, prev_x);
    mvaddch(pos->y, pos->x, ch);
    move(prev_y, prev_x);
}

void paint_block(struct Position *pos) {
    int prev_y, prev_x;
    getyx(stdscr, prev_y, prev_x);
    mvaddch(pos->y, pos->x, ACS_CKBOARD);
    mvaddch(pos->y, pos->x + 1, ACS_CKBOARD);
    move(prev_y, prev_x);
}

void paint_rect(struct Rectangle *rect) {
    int prev_y, prev_x;
    getyx(stdscr, prev_y, prev_x);

    int y = rect->y;
    int x = rect->x;
    int height = rect->height;
    int width = rect->width;

    int cur_y = y;
    int cur_x = x;

    for (int i = 0; i < height; i++) {
        mvaddch(cur_y, cur_x, ACS_VLINE);
        mvaddch(cur_y, cur_x + (width * 2) - 1, ACS_VLINE);
        cur_y++;
    }
    cur_y = y;
    cur_x = x;
    for (int i = 0; i < width * 2; i++) {
        mvaddch(cur_y, cur_x, ACS_HLINE);
        mvaddch(cur_y + height - 1, cur_x, ACS_HLINE);
        cur_x++;
    }

    mvaddch(y, x, ACS_ULCORNER);
    mvaddch(y, x + (width * 2) - 1, ACS_URCORNER);
    mvaddch(y + height - 1, x, ACS_LLCORNER);
    mvaddch(y + height - 1, x + (width * 2) - 1, ACS_LRCORNER);

    move(prev_y, prev_x);
}

void paint_block_in_rect(struct Position *pos, struct Rectangle *rect) {
    int actual_y = rect->y + pos->y + 1;
    int actual_x = rect->x + (2 * pos->x) + 1;
    struct Position new_pos = { actual_y, actual_x };
    paint_block(&new_pos);
}
