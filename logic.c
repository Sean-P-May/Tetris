#include "tetrimino_bag.c"
#include <bits/time.h>
#include <curses.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#define GAME_LOGIC_WIDTH 10
#define GAME_LOGIC_HEIGHT 25
#define PLAY_AREA_WIDTH                                                        \
  GAME_LOGIC_WIDTH * 2 // *2 because emjois take up two spaces
#define PLAY_AREA_HEIGHT GAME_LOGIC_HEIGHT

const int secInms = 1000;
int logic_area_state[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH];
int logic_area_frame[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH];

int score;

enum Direction { LEFT, RIGHT, DOWN };

enum Rotation {CW, CCW};

const char *SQUARES[] = {
    "  ", // 0
    "🟥", // 1
    "🟧", // 2
    "🟨", // 3
    "🟩", // 4
    "🟦", // 5
    "🟪", // 6
    "🟫", // 7
    "⬛", // 8
    "⬜"  // 9
};

int level = 1;
int speed = 2500; // milliseconds

int gravity_speed = 1; // seconds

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

void draw_pretty_frame(int frame[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH]) {

  for (int row = 0; row < PLAY_AREA_HEIGHT; row++) {
    move(row, 0);
    for (int col = 0; col < GAME_LOGIC_WIDTH; col++) {
      if (frame[row][col] > 0) {
        addstr(SQUARES[frame[row][col]]);
      } else {
        addstr("  ");
      }
    }
  }
  //temp solution to test score, TODO: update to prettier later ?
  move(0,2*GAME_LOGIC_WIDTH+1);
  char score_str[10] = "score: 00";
  sprintf(score_str, "score: %2d", score);
  addstr(score_str);

  refresh();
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

      if (board_x < 0 || board_x >= GAME_LOGIC_WIDTH) {
        return false;
      }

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

bool can_move(Tetrimino *current, enum Direction direction) {
  int x = current->position.x;
  int y = current->position.y;

  switch (direction) {
  case LEFT:
    x--;
    break;
  case RIGHT:
    x++;
    break;
  case DOWN:
    y++;
    break;
  }

  int (*shape)[SHAPE_LENGTH] = current->shape[current->rotation];

  for (int row = 0; row < SHAPE_LENGTH; row++) {
    for (int col = 0; col < SHAPE_LENGTH; col++) {

      // ignore empty parts of the 4x4 shape
      if (shape[row][col] == 0) {
        continue;
      }

      int board_x = x + col;
      int board_y = y + row;

      // check bounds of the board array
      if (board_x < 0 || board_x >= GAME_LOGIC_WIDTH || board_y < 0 ||
          board_y >= GAME_LOGIC_HEIGHT) {
        return false;
      }

      if (logic_area_state[board_y][board_x] > 0) {
        return false;
      }
    }
  }

  return true;
}
bool can_rotate(Tetrimino *current, enum Rotation direction) {
  int (*next_rotation)[SHAPE_LENGTH];
  switch (direction) {
  case CW:
    next_rotation = current->shape[(current->rotation + 1) % ROTATION];
    break;
  case CCW:
    next_rotation = current->shape[(current->rotation + ROTATION - 1) % ROTATION]; // +3 so it doesnt go negative
    break;
  }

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

void rotate(Tetrimino *current, enum Rotation direction) {
  if (can_rotate(current, direction)) {
    switch (direction) {
    case CW:
      current->rotation = (current->rotation + 1) % ROTATION;
      break;
    case CCW:
      current->rotation = (current->rotation + ROTATION - 1) % ROTATION;
      break;
    }
    return;
  }
  //Check if it can be rotated if it were x-1 (left)
  if (can_move(current, LEFT)) {
    current->position.x--;
    if (can_rotate(current, direction)) {
      switch (direction) {
      case CW:
        current->rotation = (current->rotation + 1) % ROTATION;
        break;
      case CCW:
        current->rotation = (current->rotation + ROTATION - 1) % ROTATION;
        break;
      }
      return;
    }
    // check if it could be rotated if it was x-2 (2 left) (special case for I-block)
    else if (can_move(current, LEFT)) {
      current->position.x--;
      if (can_rotate(current, direction)) {
        switch (direction) {
        case CW:
          current->rotation = (current->rotation + 1) % ROTATION;
          break;
        case CCW:
          current->rotation = (current->rotation + ROTATION - 1) % ROTATION;
          break;
        }
        return;
      } else { // move back to old x
        current->position.x += 2;
      }
    } else { // move back to old x
      current->position.x++;
    }
  }
  

    //Check if it can be rotated if it were x+1 (right)
  if (can_move(current, RIGHT)) {
    current->position.x++;
    if (can_rotate(current, direction)) {
      switch (direction) {
      case CW:
        current->rotation = (current->rotation + 1) % ROTATION;
        break;
      case CCW:
        current->rotation = (current->rotation + ROTATION - 1) % ROTATION;
        break;
      }
      return;
    } else { // move back to old x
      current->position.x--;
    }
  }
}

int clear_lines() {
  int lines = 0; // total # of lines, 0 to 4
  for (int row = 0; row < GAME_LOGIC_HEIGHT; row++) {
    bool complete = true; // boolean to check if each row is filled, assumed true until proven false
    for (int col = 0; col < GAME_LOGIC_WIDTH; col++) {
      if (logic_area_state[row][col] == 0)
      {
        complete = false;
        break; // if one spot is empty we don't care about the rest
      }
    }
    if (complete) // if row is full (to be cleared)
    {
      // move everything above the row down by one, TODO: play animation (?)
      for (int i = row; i >= 0; i--) // reversed so above rows aren't already overwritten
      {
        for (int col = 0; col < GAME_LOGIC_WIDTH; col++)
        {
          if (i == 0) {
            logic_area_state[i][col] = 0; // empty for top row
          } else {
            logic_area_state[i][col] = logic_area_state[i-1][col]; // contents of the row above
          }
        }
      }
      row--; // since rows moved down, the loop would skip a row
      lines++;
    }
  }
  return lines; // return how many lines cleared
}

void copy_frame_to_state() {
  for (int row = 0; row < GAME_LOGIC_HEIGHT; row++) {
    for (int col = 0; col < GAME_LOGIC_WIDTH; col++) {
      logic_area_state[row][col] = logic_area_frame[row][col];
    }
  }
}

void show_message(char* message) {
  move(GAME_LOGIC_HEIGHT/2, 0);
  addstr("                    ");
  refresh();
  move(GAME_LOGIC_HEIGHT/2, 0);
  addstr(message);
  refresh();
}

void pause_game() {
  show_message("PAUSED");
  while (getch() != 'p') {
    ;
  }
  char msg[2] = {0};
  for (int i = 3; i > 0; i--) {
    msg[0] = i+'0';
    show_message(msg);
    sleep(gravity_speed);
  }
  return;
}

int check_win_lose() {
  if (score >= 20)
  {
    return 1;
  }
  for (int col = 0; col < GAME_LOGIC_WIDTH; col++)
  {
    if (logic_area_state[0][col] != 0)
    {
      return -1;
    }
  }
  return 0;
}

uint64_t get_time() {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

void input_switch(Tetrimino *currentShape) {
  int input = getch();

  switch (input) {
  case KEY_UP:
  case 'e':
  case 'w':
    rotate(currentShape, CW);
    break;

  case 'q':
    rotate(currentShape, CCW);
    break;


  case KEY_LEFT:
  case 'a':
    if (can_move(currentShape, LEFT)) {
      currentShape->position.x--;
    }
    break;

  case KEY_RIGHT:
  case 'd':
    if (can_move(currentShape, RIGHT)) {
      currentShape->position.x++;
    }
    break;

  case KEY_DOWN:
  case 's':
    if (can_move_down(currentShape)) {
      currentShape->position.y++;
    }
    break;
  case 'p':
    pause_game();
    break;
  }
}
void game_logic_loop() {
  int active = 1;
  while (active) {
    bool delay = false; // 1 more opportunity to move piece before it lands, to make things like t-spins possible
    Tetrimino currentShape = next_piece();
    while (can_move_down(&currentShape) || !delay) {
      uint64_t time = get_time();
      while (get_time() < time + secInms) {
        input_switch(&currentShape);
        // flushinp();
        generate_frame(&currentShape);
        draw_pretty_frame(logic_area_frame);
      }
      if (can_move_down(&currentShape)) {
        currentShape.position.y++;
      } else {
        delay = true;
      }
    }

    generate_frame(&currentShape);
    copy_frame_to_state();
    score += clear_lines(); // score = number of lines cleared
    int w_or_l = check_win_lose();
    switch(w_or_l) {
    case 1:
      show_message("YOU WIN!");
      active = 0;
      break;
    case -1:
      show_message("YOU LOSE!");
      active = 0;
      break;
    }
  }

  sleep(3);
  endwin();
}

int debug_main() {

  Tetrimino currentShape = next_piece();
  int i = 0;
  while (1) {
    if (i == 5)
      currentShape.rotation++;
    generate_frame(&currentShape);
    draw_pretty_frame(logic_area_frame);

    if (!can_move_down(&currentShape))
      break;

    currentShape.position.y++;
    i++;
  }

  copy_frame_to_state();

  currentShape = next_piece();
  currentShape.position.x += 1;
  i = 0;
  while (1) {
    if (i == 5)
      currentShape.rotation++;
    generate_frame(&currentShape);
    draw_pretty_frame(logic_area_frame);

    if (!can_move_down(&currentShape))
      break;

    currentShape.position.y++;
    i++;
  }

  copy_frame_to_state();

  currentShape = next_piece();
  currentShape.position.x += 1;
  i = 0;
  while (1) {
    if (i == 2)
      currentShape.rotation++;

    if (i == 5)
      currentShape.rotation++;

    generate_frame(&currentShape);
    draw_pretty_frame(logic_area_frame);

    if (!can_move_down(&currentShape))
      break;

    currentShape.position.y++;
    i++;
  }
  clear_lines();
  endwin(); // reset terminal (for ease of use)
  sleep(1);
}
