#include <locale.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "logic.c"


// main func by Sean May
int main() {
  srand(time(NULL));// Seed the random number generator with the current time for varied results
  setlocale(LC_ALL, ""); // Set locale to the system default (enables proper character encoding)

  initscr(); // Initialize the ncurses screen
  noecho();  // Disable automatic echoing of typed characters to the screen
  curs_set(0);  // Hide the cursor
  keypad(stdscr, TRUE);  // Enable special key input (arrows, function keys, etc.) for the standard screen
  nodelay(stdscr, TRUE); // Make getch() non-blocking — returns ERR immediately if no input is available
  draw_ui(); // draws init ui elements
  game_logic_loop();
}
