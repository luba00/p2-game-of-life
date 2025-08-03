#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>

#define FIELD_LEN 80
#define FIELD_HEIGHT 25
#define ALIVE_CHAR '*'
#define DEAD_CHAR ' '
#define BASE_DELAY 100
#define MIN_SPEED 0.6f
#define MAX_SPEED 1.9f

int** allocate(int rows, int cols);
void free_mem(int** mem, int rows);
int** generate_field();
int get_neighbours(int** field, int x, int y);
void print_field(int** field, float speed);
int update_field(int** field);
int check_empty(int** field);

int main() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    refresh();

    int** field = generate_field();
    if (field == NULL) {
        endwin();
        return 1;
    }

    float speed = 1.0f;
    int delay = BASE_DELAY;
    int running = 1;
    int paused = 0;

    while (running) {
        int ch = getch();
        switch (ch) {
            case ' ':
                running = 0;
                break;
            case 'p':
            case 'P':
                paused = !paused;
                break;
            case 'a':
            case 'A':
                if (speed < MAX_SPEED) {
                    speed += 0.1f;
                    delay = BASE_DELAY / speed;
                }
                break;
            case 'z':
            case 'Z':
                if (speed > MIN_SPEED) {
                    speed -= 0.1f;
                    delay = BASE_DELAY / speed;
                }
                break;
        }

        if (!paused) {
            if (!update_field(field) || check_empty(field)) {
                running = 0;
            }
        }

        clear();
        print_field(field, speed);
        refresh();
        napms(delay);
    }

    free_mem(field, FIELD_HEIGHT);
    endwin();
    return 0;
}

int** allocate(int rows, int cols) {
    int** matrix = malloc(rows * sizeof(int*));
    if (!matrix) return NULL;
    
    for (int i = 0; i < rows; i++) {
        matrix[i] = malloc(cols * sizeof(int));
        if (!matrix[i]) {
            for (int j = 0; j < i; j++) free(matrix[j]);
            free(matrix);
            return NULL;
        }
    }
    return matrix;
}

void free_mem(int** mem, int rows) {
    for (int i = 0; i < rows; i++) free(mem[i]);
    free(mem);
}

int** generate_field() {
    int** field = allocate(FIELD_HEIGHT, FIELD_LEN);
    if (!field) return NULL;
    
    for (int i = 0; i < FIELD_HEIGHT; i++) {
        for (int j = 0; j < FIELD_LEN; j++) {
            int c = getchar();
            if (c == '1') field[i][j] = 1;
            else if (c == '0') field[i][j] = 0;
            else {
                free_mem(field, FIELD_HEIGHT);
                return NULL;
            }
        }
        while (getchar() != '\n');
    }
    return field;
}

int get_neighbours(int** field, int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;
            int nx = (x + dx + FIELD_LEN) % FIELD_LEN;
            int ny = (y + dy + FIELD_HEIGHT) % FIELD_HEIGHT;
            if (field[ny][nx]) count++;
        }
    }
    return count;
}

void print_field(int** field, float speed) {
    for (int i = 0; i < FIELD_HEIGHT; i++) {
        for (int j = 0; j < FIELD_LEN; j++) {
            printw("%c", field[i][j] ? ALIVE_CHAR : DEAD_CHAR);
        }
        printw("\n");
    }
    printw("Speed: %.1f (A = + ; Z = -) | P: Pause | Space: Exit", speed);
}

int update_field(int** field) {
    int** new_field = allocate(FIELD_HEIGHT, FIELD_LEN);
    if (!new_field) return 0;
    
    int changed = 0;
    for (int i = 0; i < FIELD_HEIGHT; i++) {
        for (int j = 0; j < FIELD_LEN; j++) {
            int neighbours = get_neighbours(field, j, i);
            if (field[i][j]) {
                if (neighbours == 2 || neighbours == 3) {
                    new_field[i][j] = 1;
                } else {
                    new_field[i][j] = 0;
                    changed = 1;
                }
            } else {
                if (neighbours == 3) {
                    new_field[i][j] = 1;
                    changed = 1;
                } else {
                    new_field[i][j] = 0;
                }
            }
        }
    }
    
    for (int i = 0; i < FIELD_HEIGHT; i++) {
        for (int j = 0; j < FIELD_LEN; j++) {
            field[i][j] = new_field[i][j];
        }
    }
    
    free_mem(new_field, FIELD_HEIGHT);
    return changed;
}

int check_empty(int** field) {
    for (int i = 0; i < FIELD_HEIGHT; i++) {
        for (int j = 0; j < FIELD_LEN; j++) {
            if (field[i][j]) return 0;
        }
    }
    return 1;
}