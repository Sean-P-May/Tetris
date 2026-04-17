

#define GAME_LOGIC_WIDTH 10
#define GAME_LOGIC_HEIGHT 18

#define PLAY_AREA_WIDTH                                                        \
  GAME_LOGIC_WIDTH * 2 // *2 because emjois take up to spaces
#define PLAY_AREA_HEIGHT GAME_LOGIC_HEIGHT

#define R_SQ 🟥;
#define O_SQ 🟧;
#define Y_SQ 🟨;
#define G_SQ 🟩;
#define B_SQ 🟦;
#define P_SQ 🟪;
#define V_SQ ⬛;
#define W_SQ ⬜;

int play_area_buffer[PLAY_AREA_HEIGHT][GAME_LOGIC_WIDTH];
int logic_area_buffer[GAME_LOGIC_HEIGHT][GAME_LOGIC_WIDTH];

int main() {}
