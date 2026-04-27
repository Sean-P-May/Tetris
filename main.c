#include "logic.c"
#include <curses.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define PLAY_AREA_WIDTH                                                        \
  GAME_LOGIC_WIDTH * 2 // *2 because emjois take up two spaces
#define PLAY_AREA_HEIGHT GAME_LOGIC_HEIGHT

int play_area_buffer[PLAY_AREA_HEIGHT][GAME_LOGIC_WIDTH];
int logic_area_buffer[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH];
void fun_anmation();

int main() {
  srand(time(NULL));
  setlocale(LC_ALL, "");

  initscr();
  noecho();
  curs_set(0);
  keypad(stdscr, TRUE);
  nodelay(stdscr, TRUE);
  game_logic_loop();
}
