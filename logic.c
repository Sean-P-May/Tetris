#include "render.c"
#include <time.h>
#include <unistd.h>

#include <stdbool.h>
const int secInms = 1000;
int logic_area_state[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH];
int logic_area_frame[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH];

int score;

enum Direction { LEFT, RIGHT, DOWN };
enum Rotation { CW, CCW };

// check if current shape can move down by Sean May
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

// check if the shape can move in a given direction by Sean May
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

// checks if current shape is able to rotate by Sean May fixed edited by Joseph
// Burns
bool can_rotate(Tetrimino *current, enum Rotation direction) {
  int (*next_rotation)[SHAPE_LENGTH];
  switch (direction) {
  case CW:
    next_rotation = current->shape[(current->rotation + 1) % ROTATION];
    break;
  case CCW:
    next_rotation =
        current->shape[(current->rotation + ROTATION - 1) %
                       ROTATION]; // +ROTATION so it doesnt go negative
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

// rotates the current shape by joesph burns
void rotate(Tetrimino *current, enum Rotation direction) {
  // Check if it can be rotated normally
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
  // Check if it can be rotated if it were x-1 (1 left)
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
    // check if it could be rotated if it was x-2 (2 left) (special case for
    // I-block)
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

  // Check if it can be rotated if it were x+1 (1 right)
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
    }
    // check if it could be rotated if it was x+2 (2 right) (special case for
    // I-block)
    else if (can_move(current, RIGHT)) {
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
        current->position.x -= 2;
      }
    } else { // move back to old x
      current->position.x--;
    }
  }
}

// clears completed lines by joesph burns
int clear_lines() {
  int lines = 0; // total # of lines, 0 to 4
  for (int row = 0; row < GAME_LOGIC_HEIGHT; row++) {
    bool complete = true; // boolean to check if each row is filled, assumed
                          // true until proven false
    for (int col = 0; col < GAME_LOGIC_WIDTH; col++) {
      if (logic_area_state[row][col] == 0) {
        complete = false;
        break; // if one spot is empty we don't care about the rest
      }
    }
    if (complete) // if row is full (to be cleared)
    {
      // play aniamtion (don't finish until done w/ all rows)
      line_clear_animation(row);

      // move everything above the row down by one
      for (int i = row; i >= 0;
           i--) // reversed so above rows aren't already overwritten
      {
        for (int col = 0; col < GAME_LOGIC_WIDTH; col++) {
          if (i == 0) {
            logic_area_state[i][col] = 0; // empty for top row
          } else {
            logic_area_state[i][col] =
                logic_area_state[i - 1][col]; // contents of the row above
          }
        }
      }
      row--; // since rows moved down, the loop would skip a row
      lines++;
    }
  }
  return lines; // return how many lines cleared
}

/* Copies the frame with the current piece in place no long able to move
 * and says it to the state array by Sean May */
void copy_frame_to_state() {
  for (int row = 0; row < GAME_LOGIC_HEIGHT; row++) {
    for (int col = 0; col < GAME_LOGIC_WIDTH; col++) {
      logic_area_state[row][col] = logic_area_frame[row][col];
    }
  }
}

// pauses game by Joseph Burns
void pause_game() {
  draw_pause();
  while (getch() != 'p') { // wait for 'p' to resume
    ;
  }
  unpause_animation();
  return;
}
// check if player has won by Joseph Burns
int check_win_lose() {
  if (score >= 20) { // if score >= 20, they win
    return 1;
  }
  for (int col = 0; col < GAME_LOGIC_WIDTH; col++) { // check if top row has any pieces, if so they lose.
    if (logic_area_state[0][col] != 0) {
      return -1;
    }
  }
  return 0;
}

/*gets the current time in milliseconds to check
 if enough time has passed to lower current piece by sean may*/
uint64_t get_time() {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

// Control input switch by Sean May and Joseph Burns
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
  case 'm':
    tileset = (tileset + 1) % 4;
    update_game_area(logic_area_frame, logic_area_state, currentShape);
    draw_next_preview();
    break;
  case 'p':
    pause_game();
    break;

  case 'l':
    toggle_debug();
  }
}

// Main logic loop by Sean May and Joseph Burns
void game_logic_loop() {
  int active = 1;
  while (active) {
    bool delay = false; // 1 more opportunity to move piece before it lands,
                        // to make things like t-spins possible
    Tetrimino currentShape = next_piece();
    draw_next_preview();
    while (can_move_down(&currentShape) || !delay) {
      uint64_t time = get_time();
      while (get_time() < time + secInms) {
        input_switch(&currentShape);
        update_game_area(logic_area_frame, logic_area_state, &currentShape);
      }
      if (can_move_down(&currentShape)) {
        currentShape.position.y++;
      } else {
        delay = true;
      }
    }

    update_game_area(logic_area_frame, logic_area_state, &currentShape);
    copy_frame_to_state();
    score += clear_lines(); // score = number of lines cleared
    update_score(score);
    int w_or_l = check_win_lose();
    switch (w_or_l) {
    case 1: // win
      draw_winner();
      active = 0;
      break;
    case -1: // lose
      draw_game_over();
      active = 0;
      break;
    } // if w_or_l == 0 then neither, do nothing
  }
  
  // end game
  sleep(3);
  endwin();
}
