#include <curses.h>
#include <locale.h>
#include <stdio.h>
#include <unistd.h>
#define GAME_LOGIC_WIDTH 10
#define GAME_LOGIC_HEIGHT 18

#define SHAPE_LENGTH 4

int logic_area_buffer[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH];

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  int shape[SHAPE_LENGTH][SHAPE_LENGTH];
  Position position;

} Tetrimino;

Tetrimino OShape = {
    .shape = {{0, 0, 0, 0}, {0, 2, 2, 0}, {0, 2, 2, 0}, {0, 0, 0, 0}},
    .position = {.x = 0, .y = 0}};
Tetrimino IShape = {
    .shape = {{5, 0, 0, 0}, {5, 0, 0, 0}, {5, 0, 0, 0}, {5, 0, 0, 0}},
    .position = {.x = 0, .y = 0}};

Tetrimino LShape = {
    .shape = {{0, 0, 0, 0}, {4, 0, 0, 0}, {4, 0, 0, 0}, {4, 4, 0, 0}},
    .position = {.x = 0, .y = 0}};

void rotate(Tetrimino *tetrimino) {
  int temp;
  int (*shape)[4] = tetrimino->shape;
  for (int i = 0; i < SHAPE_LENGTH; i++) {

    for (int j = SHAPE_LENGTH - 1; j > 0; j--) {
      temp = shape[i][j];
      shape[i][j] = shape[j][i];
      shape[j][i] = temp;
    }
  }
}

void printShape(Tetrimino *tetrimino) {
  int (*shape)[4] = tetrimino->shape;
  for (int i = 0; i < SHAPE_LENGTH; i++) {
    for (int j = 0; j < SHAPE_LENGTH; j++) {
      printf("%d", shape[i][j]);
    }
    printf("\n");
  }
}
void draw_frame(int frame[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH]) {

  for (int row = 0; row < GAME_LOGIC_HEIGHT; row++) {
    move(row, 0);
    for (int col = 0; col < GAME_LOGIC_WIDTH; col++) {
      addch(frame[row][col] + '0');
    }
  }
  refresh();
}

// int main() {
//
//   setlocale(LC_ALL, "");
//   initscr();
//   noecho();
//   curs_set(0);
//
//   logic_area_buffer[0][0] = 1;
//   logic_area_buffer[0][1] = 1;
//   logic_area_buffer[0][2] = 1;
//   logic_area_buffer[0][3] = 1;
//
//   draw_frame(logic_area_buffer);
//
//   sleep(10);
// }

int main() {
  Tetrimino currentShape = LShape;
  printShape(&currentShape);
  rotate(&currentShape);
  printShape(&currentShape);
  rotate(&currentShape);
  printShape(&currentShape);
}
