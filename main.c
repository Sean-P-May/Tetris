#include <curses.h>
#include <locale.h>
#include <unistd.h>
#define GAME_LOGIC_WIDTH 10
#define GAME_LOGIC_HEIGHT 18

#define PLAY_AREA_WIDTH                                                        \
  GAME_LOGIC_WIDTH * 2 // *2 because emjois take up two spaces
#define PLAY_AREA_HEIGHT GAME_LOGIC_HEIGHT

const char *SQUARES[] = {
    "🟥", // 0
    "🟧", // 1
    "🟨", // 2
    "🟩", // 3
    "🟦", // 4
    "🟪", // 5
    "⬛", // 6 (empty maybe)
    "⬜"  // 7
};

int play_area_buffer[PLAY_AREA_HEIGHT][GAME_LOGIC_WIDTH];
int logic_area_buffer[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH];
void fun_anmation();
int main() {
  setlocale(LC_ALL, "");

  initscr();
  noecho();
  curs_set(0);

  fun_anmation();
}

void fun_anmation() {

  int color = 0;

  for (int a = 0; a < LINES; a++) {
    move(a, 0);

    for (int i = 0; i < COLS / 2; i++) {
      addstr(SQUARES[color]);
      refresh();
      usleep(1);
    }
    if (a % 2 == 0)
      color = (color + 1) % 6;
  }

  for (int i = 0; i < 20; i += 1) {

    move(14 + i, 20);
    addstr(SQUARES[6]);
    move(14 + i, 22);
    addstr(SQUARES[6]);
    usleep(50000);
    refresh();
  }

  for (int i = 0; i < 28; i += 2) {

    move(14, 8 + i);
    addstr(SQUARES[6]);
    move(15, 8 + i);
    addstr(SQUARES[6]);
    usleep(50000);
    refresh();
  }
}
