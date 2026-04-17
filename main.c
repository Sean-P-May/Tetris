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

  addstr(SQUARES[0]);
}
