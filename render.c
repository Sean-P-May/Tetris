#include "tetrimino_bag.c"
#include <bits/time.h>
#include <curses.h>
#include <locale.h>
#include <stdbool.h>
#include <stdint.h>
#include <unistd.h>
#define GAME_LOGIC_WIDTH 10
#define GAME_LOGIC_HEIGHT 25
#define PLAY_AREA_WIDTH                                                        \
  GAME_LOGIC_WIDTH * 2 // *2 because emjois take up two spaces
#define PLAY_AREA_HEIGHT GAME_LOGIC_HEIGHT
#define SIDE_BAR 14
#define SIDEBAR_GAP
#define MIN_HEIGHT PLAY_AREA_HEIGHT + 6
#define MIN_WIDTH PLAY_AREA_WIDTH + SIDEBAR_GAP + SIDEBAR

const char *SQUARES[][10] = {{
                                 // Theme 0 - Squares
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
                             },

                             {
                                 // Theme 1 - Hearts
                                 "  ", // 0
                                 "🩷", // 1
                                 "🧡", // 2
                                 "💛", // 3
                                 "💚", // 4
                                 "💙", // 5
                                 "💜", // 6
                                 "🤎", // 7
                                 "🖤", // 8
                                 "🤍"  // 9
                             },

                             {
                                 // Theme 2 - Food
                                 "  ", // 0
                                 "🍎", // 1
                                 "🍊", // 2
                                 "🍋", // 3
                                 "🥝", // 4
                                 "🍆", // 5
                                 "🍇", // 6
                                 "🍫", // 7
                                 "🍑", // 8
                                 "🍕"  // 9

                             },
                             {
                                 // Theme 3 - Animals
                                 "  ", // 0
                                 "🐶", // 1
                                 "🐱", // 2
                                 "🐭", // 3
                                 "🐸", // 4
                                 "🐟", // 5
                                 "🐙", // 6
                                 "🐻", // 7
                                 "🐺", // 8
                                 "🐰"  // 9
                             }};

int tileset = 0;

typedef struct {
  int height;
  int width;
  int hpadding;
  int wpadding;
} Terminal_Space_Info;

Terminal_Space_Info get_terminal_space_info(int game_width, int game_height) {
  Terminal_Space_Info info;

  getmaxyx(stdscr, info.height, info.width);
  if (info.height > GAME_LOGIC_HEIGHT && info.width >) {
  }

  info.wpadding = (info.width - game_width) / 2;
  info.hpadding = (info.height - game_height) / 2;

  if (info.wpadding < 0)
    info.wpadding = 0;
  if (info.hpadding < 0)
    info.hpadding = 0;

  return info;
}

Terminal_Space_Info terminal_space_info =
    get_terminal_space_info(int game_width, int game_height)

        void
        draw_game_area_frame(int frame[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH],
                             int start_y, int start_x) {
  for (int row = 0; row < PLAY_AREA_HEIGHT; row++) {
    move(start_y + row, start_x);

    for (int col = 0; col < GAME_LOGIC_WIDTH; col++) {
      int tile = frame[row][col];

      if (tile > 0) {
        addstr(SQUARES[tileset][tile]);
      } else {
        addstr("  ");
      }
    }
  }

  // // score relative to play area
  // move(start_y, start_x + (2 * GAME_LOGIC_WIDTH) + 1);
  //
  // char score_str[20];
  // snprintf(score_str, sizeof(score_str), "score: %2d", score);
  // addstr(score_str);
  //
  refresh();
}

void update_game_area(int logic_area_frame[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH],
                      int logic_area_state[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH],
                      Tetrimino *current, int start_y, int start_x) {
  // copy current board state into frame buffer
  for (int row = 0; row < GAME_LOGIC_HEIGHT; row++) {
    for (int col = 0; col < GAME_LOGIC_WIDTH; col++) {
      logic_area_frame[row][col] = logic_area_state[row][col];
    }
  }

  // get active rotation of the piece
  int (*shape)[4] = current->shape[current->rotation];

  // overlay current piece onto frame
  for (int i = 0; i < SHAPE_LENGTH; i++) {
    for (int j = 0; j < SHAPE_LENGTH; j++) {
      if (shape[i][j] == 0)
        continue; // skip empty cells

      int x = current->position.x + j;
      int y = current->position.y + i;

      // only draw if inside bounds
      if (x >= 0 && x < GAME_LOGIC_WIDTH && y >= 0 && y < GAME_LOGIC_HEIGHT) {
        logic_area_frame[y][x] = shape[i][j];
      }
    }
  }
  draw_game_area_frame(logic_area_frame, start_y, start_x);
}

void draw_border(int start_y, int start_x) {
  const char *border = "◾️";

  // top
  for (int col = 0; col < PLAY_AREA_WIDTH + 3; col += 2) {
    move(start_y, start_x + col);
    addstr(border);
  }

  // sides
  for (int row = 1; row < PLAY_AREA_HEIGHT + 1; row++) {
    move(start_y + row, start_x);
    addstr(border);

    move(start_y + row, start_x + PLAY_AREA_WIDTH + 2);
    addstr(border);
  }

  // bottom
  for (int col = 0; col < PLAY_AREA_WIDTH + 3; col += 2) {
    move(start_y + PLAY_AREA_HEIGHT + 1, start_x + col);
    addstr(border);
  }
}

void draw_next_piece_border(int start_y, int start_x) {
  const char *border = "◾️";
  const int BOX_WIDTH = 12; // must match your doubled tiles
  const int BOX_HEIGHT = 6;

  // top
  for (int col = 0; col < BOX_WIDTH; col += 2) {
    move(start_y, start_x + col);
    addstr(border);
  }

  // sides
  for (int row = 1; row < BOX_HEIGHT; row++) {
    move(start_y + row, start_x);
    addstr(border);

    move(start_y + row, start_x + BOX_WIDTH);
    addstr(border);
  }

  // bottom
  for (int col = 0; col <= BOX_WIDTH; col += 2) {
    move(start_y + BOX_HEIGHT, start_x + col);
    addstr(border);
  }
}

void draw_next_preview(int start_y, int start_x) {
  Tetrimino next = preview_next_piece();
  int (*shape)[4] = next.shape[next.rotation];

  move(start_y, start_x);

  for (int row = 0; row < SHAPE_LENGTH; row++) {
    move(start_y + row + 1, start_x);

    for (int col = 0; col < SHAPE_LENGTH; col++) {
      int tile = shape[row][col];

      if (tile > 0) {
        addstr(SQUARES[tileset][tile]);
      } else {
        addstr("  ");
      }
    }
  }
}

void draw_bottom_bar() {
  int start_y = LINES - 1;
  int width = COLS;
  int custom_bg = 10; // pick unused color index
  init_color(custom_bg, 102, 114, 137);
  init_pair(1, COLOR_WHITE, custom_bg);
  attron(COLOR_PAIR(1));

  move(start_y, 0);

  // fill entire line with spaces (gives solid background)
  for (int i = 0; i < width; i++) {
    addch(' ');
  }

  // write text on top of it
  move(start_y, 1);
  char buf[50];
  snprintf(buf, sizeof(buf), " Pause(p) Switch Tileset: (m)", 239);
  addstr(buf);

  attroff(COLOR_PAIR(1));
}

void draw_statess_ui(int game_y, int game_x) {
  const int SIDEBAR_GAP = 6;

  int sidebar_x = game_x + (GAME_LOGIC_WIDTH * 2) + SIDEBAR_GAP;
  int sidebar_y = game_y - 1;

  start_color();

  draw_bottom_bar();
  draw_border(game_y - 1, game_x - 2);

  draw_next_piece_border(sidebar_y, sidebar_x);
}
