#include "block_text.c"
#include "tetrimino_bag.c"
#include "tiles.c"
#include <bits/time.h>
#include <curses.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

#define GAME_LOGIC_WIDTH 10
#define GAME_LOGIC_HEIGHT 25
#define PLAY_AREA_WIDTH                                                        \
  GAME_LOGIC_WIDTH * 2 // *2 because emojis take up two spaces
#define PLAY_AREA_HEIGHT GAME_LOGIC_HEIGHT
#define SIDEBAR_GAP 4
#define SIDEBAR 14
#define MIN_HEIGHT PLAY_AREA_HEIGHT + 6
#define MIN_WIDTH PLAY_AREA_WIDTH + SIDEBAR_GAP + SIDEBAR
// everything but clears lines animation was done by Sean May

int tileset = 0;

bool debug_mode = false;

// ---------------------------------------------------------------------------
// Layout — one global struct, computed once at startup via recalculate_layout()
// ---------------------------------------------------------------------------

typedef struct {
  // terminal dimensions
  int term_h, term_w;

  // top-left corner of the bordered play area (includes the 1-cell border)
  int border_y, border_x;

  // top-left corner of the actual game tiles (inside the border)
  int game_y, game_x;

  // top-left corner of the next-piece sidebar
  int sidebar_y, sidebar_x;
} Layout;

Layout layout; // global — all draw functions read from here

// Returns 0 on success, -1 if terminal is too small.
int recalculate_layout(void) {
  getmaxyx(stdscr, layout.term_h, layout.term_w);

  if (layout.term_h < MIN_HEIGHT || layout.term_w < MIN_WIDTH)
    return -1;

  // Bordered play area: emoji border = 2 terminal cols wide, 1 row tall
  const int BORDER_COLS = 2; // one emoji cell on each side
  int total_w = PLAY_AREA_WIDTH + BORDER_COLS * 2;
  int total_h = PLAY_AREA_HEIGHT + 2; // top + bottom border rows

  // sidebar box: 4 emoji tiles wide + 2 border sides = 10 terminal cols
  const int BOX_INNER_W = 8;                       // 4 emoji * 2 cols
  const int BOX_W = BOX_INNER_W + BORDER_COLS * 2; // 12

  // center the whole group (play area + gap + sidebar) horizontally
  int group_w = total_w + SIDEBAR_GAP + BOX_W;
  layout.border_x = (layout.term_w - group_w) / 2;
  layout.border_y = (layout.term_h - total_h) / 2;

  if (layout.border_x < 0)
    layout.border_x = 0;
  if (layout.border_y < 0)
    layout.border_y = 0;

  // game tiles sit one row/col inside the border
  layout.game_x = layout.border_x + BORDER_COLS;
  layout.game_y = layout.border_y + 1;

  // sidebar sits to the right of the bordered area
  layout.sidebar_x = layout.border_x + total_w + SIDEBAR_GAP;
  layout.sidebar_y = layout.border_y;

  return 0;
}

// Call right after initscr(). Exits with a message if terminal is too small.
void init_layout() {
  if (recalculate_layout() != 0) {
    endwin();
    fprintf(stderr, "Terminal too small! Need at least %d cols x %d rows.\n",
            MIN_WIDTH, MIN_HEIGHT);
    exit(1);
  }
}

// ---------------------------------------------------------------------------
// Draw functions — no position parameters, they read from the global layout
// ---------------------------------------------------------------------------

void clear_area(int y, int x, int height, int width) {
  for (int i = 0; i < height; i++) {
    move(y + i, x);
    for (int j = 0; j < width; j++) {
      addstr(" ");
    }
  }
}

void draw_game_area_frame(int frame[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH]) {
  for (int row = 0; row < PLAY_AREA_HEIGHT; row++) {
    move(layout.game_y + row, layout.game_x);

    for (int col = 0; col < GAME_LOGIC_WIDTH; col++) {
      int tile = frame[row][col];
      addstr(tile > 0 ? SQUARES[tileset][tile] : "  ");
    }
  }
  refresh();
}
void debug_draw(int y, int x,
                int logic_area_frame[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH]) {
  move(y, x);
  for (int row = 0; row < GAME_LOGIC_HEIGHT; row++) {
    move(y + row, x);
    for (int col = 0; col < GAME_LOGIC_WIDTH; col++) {
      printw("%d ", logic_area_frame[row][col]);
    }
  }
}

void toggle_debug() {
  if (debug_mode) {
    debug_mode = false;
    clear_area(layout.game_y, layout.game_x - 24, GAME_LOGIC_HEIGHT,
               GAME_LOGIC_WIDTH * 2);
    return;
  }
  debug_mode = true;
}

void update_game_area(int logic_area_frame[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH],
                      int logic_area_state[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH],
                      Tetrimino *current) {
  // copy board state into frame buffer
  for (int row = 0; row < GAME_LOGIC_HEIGHT; row++)
    for (int col = 0; col < GAME_LOGIC_WIDTH; col++)
      logic_area_frame[row][col] = logic_area_state[row][col];

  // overlay the active piece
  int (*shape)[4] = current->shape[current->rotation];

  for (int i = 0; i < SHAPE_LENGTH; i++) {
    for (int j = 0; j < SHAPE_LENGTH; j++) {
      if (shape[i][j] == 0)
        continue;

      int x = current->position.x + j;
      int y = current->position.y + i;

      if (x >= 0 && x < GAME_LOGIC_WIDTH && y >= 0 && y < GAME_LOGIC_HEIGHT)
        logic_area_frame[y][x] = shape[i][j];
    }
  }

  draw_game_area_frame(logic_area_frame);
  if (debug_mode) {
    debug_draw(layout.game_y, layout.game_x - 24, logic_area_frame);
  }
}

void draw_border() {
  const char *border = "◾️";
  int y = layout.border_y;
  int x = layout.border_x;

  // top
  for (int col = 0; col < PLAY_AREA_WIDTH + 4; col += 2) {
    move(y, x + col);
    addstr(border);
  }
  // sides
  for (int row = 1; row < PLAY_AREA_HEIGHT + 1; row++) {
    move(y + row, x);
    addstr(border);
    move(y + row, x + PLAY_AREA_WIDTH + 2);
    addstr(border);
  }
  // bottom
  for (int col = 0; col < PLAY_AREA_WIDTH + 4; col += 2) {
    move(y + PLAY_AREA_HEIGHT + 1, x + col);
    addstr(border);
  }
}

void draw_next_piece_border() {
  const char *border = "◾️";
  const int BOX_WIDTH = 12;
  const int BOX_HEIGHT = 6;
  int y = layout.sidebar_y;
  int x = layout.sidebar_x;

  // top
  for (int col = 0; col <= BOX_WIDTH; col += 2) {
    move(y, x + col);
    addstr(border);
  }

  move(y, x);
  addstr("Next");
  // sides
  for (int row = 1; row < BOX_HEIGHT; row++) {
    move(y + row, x);
    addstr(border);
    move(y + row, x + BOX_WIDTH);
    addstr(border);
  }
  // bottom
  for (int col = 0; col <= BOX_WIDTH; col += 2) {
    move(y + BOX_HEIGHT, x + col);
    addstr(border);
  }
}

void draw_next_preview() {
  Tetrimino next = preview_next_piece();
  int (*shape)[4] = next.shape[next.rotation];

  // box inner area is 8 terminal cols wide (4 emoji tiles)
  // each emoji tile is 2 cols — center SHAPE_LENGTH tiles inside 4 slots
  const int BOX_INNER_W = 8;
  int piece_w = SHAPE_LENGTH * 2;
  int x_offset = (BOX_INNER_W - piece_w) / 2 + 1;

  // sidebar_x is the left border of the box; inner tiles start 2 cols in
  int x = layout.sidebar_x + 2 + x_offset;
  int y = layout.sidebar_y + 2; // skip top border row

  for (int row = 0; row < SHAPE_LENGTH; row++) {
    for (int col = 0; col < SHAPE_LENGTH; col++) {
      int tile = shape[row][col];
      move(y + row, x + col * 2);
      addstr(tile > 0 ? SQUARES[tileset][tile] : "  ");
    }
  }
}

void update_score(int score) {
  move(layout.sidebar_y + 8, layout.sidebar_x + 1);
  printw("lines: %d", score);
}
// By Sean May edited by Joesph Burns
void draw_bottom_bar() {
  int custom_bg = 10;

  move(LINES - 1, 0);
  for (int i = 0; i < COLS - i; i++)
    addch(' ');

  move(LINES - 1, layout.game_x - 28);
  addstr("Quit(ctrl-c) Left(a/←) Down(s/↓) Right(d/→) RotateCW(w/e/↑) "
         "RotateCCW(q)  "
         "Pause(p) Switch Tileset(m)");
}

void draw_block_text(const char **block_text, int y, int x) {
  for (int i = 0; block_text[i] != NULL; i++) {
    move(y + i, x);
    addstr(block_text[i]);
  }
}
// draws exploding emoji before deleting lines by Joesph Burns
void line_clear_animation(int row) {
  clear_area(layout.game_y + row, layout.game_x, 0, GAME_LOGIC_WIDTH); // clear current row
  draw_block_text(row_clear, layout.game_y + row, layout.game_x); // draw line of explosion emojis
  refresh();
  usleep(1000000 / 8); // 1/5 s
}

void draw_pause() {
  draw_block_text(pause_block, layout.sidebar_y + 14, layout.sidebar_x + 4);
}

void unpause_animation() {
  int x = layout.sidebar_x + 4;
  int y = layout.sidebar_y + 14;
  clear_area(y, x, 5, 8);
  for (int j = 1; j < 4; j++) {
    const char **block = unpause_frames[j];

    draw_block_text(block, y, x);

    refresh();
    usleep(1000000);
    clear_area(y, x, 5, 8);
  }
}

void draw_full_screen_text(const char **block_text, int offset_y,
                           int offset_x) {
  clear();
  clear_area(0, 0, layout.term_h, layout.term_w);

  int y = layout.game_y + offset_y;
  int x = layout.game_x + offset_x;

  draw_block_text(block_text, y, x);

  refresh();
}

void draw_winner() { draw_full_screen_text(winner_text, 8, -10); }

void draw_title() {
  draw_full_screen_text(title_text, 8, -10);
  sleep(2);
  clear();
}
void draw_game_over() {
  draw_full_screen_text(game_over_text, 8, -20);
  sleep(3);
}
void draw_ui() {
  init_layout();
  draw_title();
  update_score(0);

  draw_bottom_bar();
  draw_border();
  draw_next_piece_border();
  unpause_animation();
}
