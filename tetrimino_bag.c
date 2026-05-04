#include <stdlib.h>

#include "tetrimino.c"
#define SETS 3
#define SET_SIZE 7
#define TOTAL_TETRIMINOS (SETS * SET_SIZE)

// all by Sean May

struct Tetrimino_Bag {
  int current_items;
  Tetrimino items[TOTAL_TETRIMINOS];
};

Tetrimino set[SET_SIZE] = {OShape, IShape, SShape, ZShape,
                           TShape, LShape, JShape};

struct Tetrimino_Bag _tetrimino_bag;

void _fill_bag() {

  int _index = 0;
  for (int i = 0; i < SETS; i++) {
    for (int j = 0; j < SET_SIZE; j++)
      _tetrimino_bag.items[_index++] = set[j];
  }
  _tetrimino_bag.current_items = TOTAL_TETRIMINOS;
}

void _shuffle_bag() {
  for (int i = TOTAL_TETRIMINOS - 1; i > 0; i--) {
    int j = rand() % (i + 1);

    Tetrimino temp = _tetrimino_bag.items[i];
    _tetrimino_bag.items[i] = _tetrimino_bag.items[j];
    _tetrimino_bag.items[j] = temp;
  }
}

Tetrimino next_piece() {
  if (_tetrimino_bag.current_items <= 0) {
    _fill_bag();
    _shuffle_bag();
  }
  _tetrimino_bag.current_items--;

  return _tetrimino_bag.items[_tetrimino_bag.current_items];
}

Tetrimino preview_next_piece() {
  if (_tetrimino_bag.current_items <= 1) {
    _fill_bag();
    _shuffle_bag();
  }
  return _tetrimino_bag.items[_tetrimino_bag.current_items - 1];
}
