#include "tetrimino.c"
#include <curses.h>
#include <locale.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>
#define GAME_LOGIC_WIDTH 10
#define GAME_LOGIC_HEIGHT 18

int logic_area_state[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH];
int logic_area_frame[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH];

void printShape(Tetrimino *tetrimino) {
  int (*shape)[4][4] = tetrimino->shape;
  for (int i = 0; i < SHAPE_LENGTH; i++) {
    for (int j = 0; j < SHAPE_LENGTH; j++) {
      printf("%d", shape[tetrimino->rotation][i][j]);
    }
    printf("\n");
  }
}

void generate_frame(Tetrimino *current) {
  // copy state to frame
  for (int row = 0; row < GAME_LOGIC_HEIGHT; row++) {
    for (int col = 0; col < GAME_LOGIC_WIDTH; col++) {
      logic_area_frame[row][col] = logic_area_state[row][col];
    }
  }

  int (*shape)[4] = current->shape[current->rotation];

  for (int i = 0; i < SHAPE_LENGTH; i++) {
    for (int j = 0; j < SHAPE_LENGTH; j++) {

      if (shape[i][j] == 0)
        continue;

      int x = current->position.x + j;
      int y = current->position.y + i;

      // bounds check
      if (x >= 0 && x < GAME_LOGIC_WIDTH && y >= 0 && y < GAME_LOGIC_HEIGHT) {

        logic_area_frame[y][x] = shape[i][j];
      }
    }
  }
}

void draw_frame(int frame[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH]) {

  for (int row = 0; row < GAME_LOGIC_HEIGHT; row++) {
    move(row, 0);
    for (int col = 0; col < GAME_LOGIC_WIDTH; col++) {
      if (frame[row][col] > 0) {
        addch(frame[row][col] + '0');
      } else {
        addch(' ');
      }
    }
  }
  refresh();
  usleep(500000);
}
bool can_move_down(Tetrimino *current) {
  int (*shape)[SHAPE_LENGTH] = current->shape[current->rotation];

  for (int row = 0; row < SHAPE_LENGTH; row++) {
    for (int col = 0; col < SHAPE_LENGTH; col++) {
      if (shape[row][col] == 0) {
        continue;
      }

      // If this block has another block from the same piece below it,
      // it is not on the bottom edge, so skip it.
      if (row + 1 < SHAPE_LENGTH && shape[row + 1][col] != 0) {
        continue;
      }

      int board_y = current->position.y + row;
      int board_x = current->position.x + col;

      int next_y = board_y + 1;

      // bottom of board
      if (next_y >= GAME_LOGIC_HEIGHT) {
        return false;
      }

      // collision with locked state
      if (logic_area_state[next_y][board_x] != 0) {
        return false;
      }
    }
  }

  return true;
}

bool can_rotate(Tetrimino *current) {
  int (*next_rotation)[SHAPE_LENGTH] =
      current->shape[(current->rotation + 1) % ROTATION];

  int x = current->position.x;
  int y = current->position.y;

  for (int row = 0; row < SHAPE_LENGTH; row++) {
    for (int col = 0; col < SHAPE_LENGTH; col++) {

      if (next_rotation[row][col] == 0)
        continue;

      int board_x = x + col;
      int board_y = y + row;

      // bounds check
      if (board_x < 0 || board_x >= GAME_LOGIC_WIDTH || board_y < 0 ||
          board_y >= GAME_LOGIC_HEIGHT) {
        return false;
      }

      // collision check
      if (logic_area_state[board_y][board_x] > 0) {
        return false;
      }
    }
  }

  return true;
}

int main() {

  setlocale(LC_ALL, "");
  initscr();
  noecho();
  curs_set(0);
  for (int j = 0; GAME_LOGIC_WIDTH > j; j++) {
    logic_area_state[GAME_LOGIC_HEIGHT - 1][j] = 1;
  }

  Tetrimino currentShape = LShape;
  int i = 0;
  while (1) {
    if (i == 5)
      currentShape.rotation++;
    generate_frame(&currentShape);
    draw_frame(logic_area_frame);

    if (!can_move_down(&currentShape))
      break;

    currentShape.position.y++;
    i++;
  }

  sleep(1);
}
