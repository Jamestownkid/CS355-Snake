#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 22       // 20 playable spaces plus two walls
#define WIN_LENGTH 42 // Half of the 84 border characters
#define SPEED 150     // Wait 150 milliseconds between moves
// x is the column, y is the row
struct Point {
    int x;
    int y;
};

struct Point snake[WIN_LENGTH];
struct Point food;
int length = 3;
int dx = 1, dy = 0; // Start moving right.

// check if a spot is already taken by the snake
int on_snake(int x, int y, int count) {
    int i;
    for (i = 0; i < count; i++) {
        if (snake[i].x == x && snake[i].y == y)
            return 1;
    }
    return 0;
}

// find an empty spot for food
void place_food(void) {
    // keep picking spots if the snake is there
    do {
        food.x = rand() % 20 + 1;
        food.y = rand() % 20 + 1;
    } while (on_snake(food.x, food.y, length));
}
