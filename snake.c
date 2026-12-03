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
// draw the board and the snake
void draw_game(void) {
    int i;
    clear();
    // draw all four walls
    for (i = 0; i < SIZE; i++) {
        mvaddch(0, i, '#');
        mvaddch(SIZE - 1, i, '#');
        mvaddch(i, 0, '#');
        mvaddch(i, SIZE - 1, '#');
    }
    // * is food, @ is the head and o is the body
    mvaddch(food.y, food.x, '*');
    mvaddch(snake[0].y, snake[0].x, '@');
    for (i = 1; i < length; i++)
        mvaddch(snake[i].y, snake[i].x, 'o');
    mvprintw(SIZE, 0, "Length: %d/%d", length, WIN_LENGTH);
    mvprintw(SIZE + 1, 0, "Arrow keys | Q to quit");
    refresh();
}
// change direction but dont let it go backwards
void change_direction(int key) {
    if (key == KEY_UP && dy == 0) {
        dx = 0; dy = -1;
    } else if (key == KEY_DOWN && dy == 0) {
        dx = 0; dy = 1;
    } else if (key == KEY_LEFT && dx == 0) {
        dx = -1; dy = 0;
    } else if (key == KEY_RIGHT && dx == 0) {
        dx = 1; dy = 0;
    }
}

// move the snake and check if the game is over
int move_snake(void) {
    int i, count, eating;
    int x = snake[0].x + dx;
    int y = snake[0].y + dy;

    // Hit the wall and it's game over.
    if (x <= 0 || x >= SIZE - 1 || y <= 0 || y >= SIZE - 1)
        return -1;

    // did we land on the food?
    eating = (x == food.x && y == food.y);
    count = length;
    // the last piece moves out of the way if we didnt eat
    if (!eating)
        count--;
    if (on_snake(x, y, count))
        return -1;

    // If we grab food, add one more segment.
    if (eating)
        length++;
    // start from the tail so we dont lose the old positions
    for (i = length - 1; i > 0; i--)
        snake[i] = snake[i - 1];
    // now move the head
    snake[0].x = x;
    snake[0].y = y;

    if (length == WIN_LENGTH)
        return 1;
    if (eating)
        place_food();
    return 0;
}

// set up the game and keep it running until we win or lose
int main(void) {
    int i, key, result = 0;
    // Use the current time so food locations change each game.
    srand((unsigned int)time(NULL));
    // start curses and set up keyboard input
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    if (LINES < 25 || COLS < 25) {
        endwin();
        fprintf(stderr, "Make the terminal at least 25 rows by 25 columns.\n");
        return 1;
    }
    start_color();
    use_default_colors();

    init_pair(1, COLOR_YELLOW, -1);
    init_pair(2, COLOR_GREEN, -1);
    init_pair(3, COLOR_CYAN, -1);
    init_pair(4, COLOR_MAGENTA, -1);
    init_pair(5, COLOR_RED, -1);

    // Start with three pieces in the middle.
    for (i = 0; i < length; i++) {
        snake[i].x = 11 - i;
        snake[i].y = 11;
    }

    place_food();
    nodelay(stdscr, TRUE);

    while (result == 0) {
        draw_game();
        napms(SPEED);

        key = getch();

        if (key == 'q' || key == 'Q')
            break;

        change_direction(key);

        int old_length = length;
        result = move_snake();

        // Make sparkles rain whenever food is eaten .
        if (length > old_length) {
            int sparkle_x[30];
            int sparkle_y[30];

            for (int j = 0; j < 30; j++) {
                sparkle_x[j] = rand() % 20 + 1;
                sparkle_y[j] = rand() % 20;
            }

            for (int frame = 0; frame < 12; frame++) {
                draw_game();

                for (int j = 0; j < 30; j++) {
                    int x = sparkle_x[j];
                    int y = (sparkle_y[j] + frame) % 20 + 1;

                    attron(COLOR_PAIR(j % 5 + 1) | A_BOLD);
                    mvaddch(y, x, j % 2 == 0 ? '*' : '+');
                    attroff(COLOR_PAIR(j % 5 + 1) | A_BOLD);
                }

                refresh();
                napms(40);
            }

            draw_game();
        }
    }

    nodelay(stdscr, FALSE);

    clear();

    if (length >= WIN_LENGTH)
        mvprintw(10, 5, "YOU WIN!");
    else if (key == 'q' || key == 'Q')
        mvprintw(10, 5, "Game ended.");
    else
        mvprintw(10, 5, "GAME OVER!");

    mvprintw(12, 5, "Score: %d", length - 3);
    mvprintw(14, 5, "Press any key to exit.");

    refresh();
    getch();
    endwin();

    return 0;
}


