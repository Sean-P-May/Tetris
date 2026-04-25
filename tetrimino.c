#define SHAPE_LENGTH 4
#define ROTATION 4

#define EMPTY 0
#define Z_ID 1
#define O_ID 2
#define I_ID 3
#define S_ID 4
#define T_ID 5
#define J_ID 6
#define L_ID 9

// const char *SQUARES[] = {
//     "  ", // 0
//     "🟥", // 1
//     "🟧", // 2
//     "🟨", // 3
//     "🟩", // 4
//     "🟦", // 5
//     "🟪", // 6
//     "🟫"  // 7
//     "⬛", // 8 
//     "⬜"  // 9
// };

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  int shape[ROTATION][SHAPE_LENGTH][SHAPE_LENGTH];
  int rotation;
  Position position;

} Tetrimino;

Tetrimino OShape = {
    .shape = {
        {
            {0   , 0    , 0    , 0   },
            {0   , O_ID , O_ID , 0   },
            {0   , O_ID , O_ID , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , 0    , 0    , 0   },
            {0   , O_ID , O_ID , 0   },
            {0   , O_ID , O_ID , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , 0    , 0    , 0   },
            {0   , O_ID , O_ID , 0   },
            {0   , O_ID , O_ID , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , 0    , 0    , 0   },
            {0   , O_ID , O_ID , 0   },
            {0   , O_ID , O_ID , 0   },
            {0   , 0    , 0    , 0   },
        },
    },
    .rotation = 0,
    .position = {.x = 4, .y = 0},
};

Tetrimino IShape = {
    .shape = {
        {
            {0   , I_ID , 0    , 0   },
            {0   , I_ID , 0    , 0   },
            {0   , I_ID , 0    , 0   },
            {0   , I_ID , 0    , 0   },
        },
        {
            {0   , 0    , 0    , 0   },
            {I_ID, I_ID , I_ID , I_ID},
            {0   , 0    , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , 0    , I_ID , 0   },
            {0   , 0    , I_ID , 0   },
            {0   , 0    , I_ID , 0   },
            {0   , 0    , I_ID , 0   },
        },
        {
            {0   , 0    , 0    , 0   },
            {0   , 0    , 0    , 0   },
            {I_ID, I_ID , I_ID , I_ID},
            {0   , 0    , 0    , 0   },
        },
    },
    .rotation = 0,
    .position = {.x = 4, .y = 0},
};

Tetrimino SShape = {
    .shape = {
        {
            {0   , 0    , 0    , 0   },
            {0   , S_ID , S_ID , 0   },
            {S_ID, S_ID , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , 0    , 0    , 0   },
            {0   , S_ID , 0    , 0   },
            {0   , S_ID , S_ID , 0   },
            {0   , 0    , S_ID , 0   },
        },
        {
            {0   , 0    , 0    , 0   },
            {0   , 0    , 0    , 0   },
            {0   , S_ID , S_ID , 0   },
            {S_ID, S_ID , 0    , 0   },
        },
        {
            {0   , 0    , 0    , 0   },
            {S_ID, 0    , 0    , 0   },
            {S_ID, S_ID , 0    , 0   },
            {0   , S_ID , 0    , 0   },
        },
    },
    .rotation = 0,
    .position = {.x = 3, .y = 0},
};

Tetrimino ZShape = {
    .shape = {
        {
            {0   , 0    , 0    , 0   },
            {Z_ID, Z_ID , 0    , 0   },
            {0   , Z_ID , Z_ID , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , 0    , Z_ID , 0   },
            {0   , Z_ID , Z_ID , 0   },
            {0   , Z_ID , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , 0    , 0    , 0   },
            {Z_ID, Z_ID , 0    , 0   },
            {0   , Z_ID , Z_ID , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , 0    , Z_ID , 0   },
            {0   , Z_ID , Z_ID , 0   },
            {0   , Z_ID , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
    },
    .rotation = 0,
    .position = {.x = 3, .y = 0},
};

Tetrimino TShape = {
    .shape = {
        {
            {0   , 0    , 0    , 0   },
            {T_ID, T_ID , T_ID , 0   },
            {0   , T_ID , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , T_ID , 0    , 0   },
            {T_ID, T_ID , 0    , 0   },
            {0   , T_ID , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , T_ID , 0    , 0   },
            {T_ID, T_ID , T_ID , 0   },
            {0   , 0    , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , T_ID , 0    , 0   },
            {0   , T_ID , T_ID , 0   },
            {0   , T_ID , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
    },
    .rotation = 0,
    .position = {.x = 3, .y = 0},
};

Tetrimino JShape = {
    .shape = {
        {
            {J_ID, 0    , 0    , 0   },
            {J_ID, J_ID , J_ID , 0   },
            {0   , 0    , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , J_ID , J_ID , 0   },
            {0   , J_ID , 0    , 0   },
            {0   , J_ID , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , 0    , 0    , 0   },
            {J_ID, J_ID , J_ID , 0   },
            {0   , 0    , J_ID , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , J_ID , 0    , 0   },
            {0   , J_ID , 0    , 0   },
            {J_ID, J_ID , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
    },
    .rotation = 0,
    .position = {.x = 3, .y = 0},
};

Tetrimino LShape = {
    .shape = {
        {
            {0   , 0    , L_ID , 0   },
            {L_ID, L_ID , L_ID , 0   },
            {0   , 0    , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , L_ID , 0    , 0   },
            {0   , L_ID , 0    , 0   },
            {0   , L_ID , L_ID , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {0   , 0    , 0    , 0   },
            {L_ID, L_ID , L_ID , 0   },
            {L_ID, 0    , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
        {
            {L_ID, L_ID , 0    , 0   },
            {0   , L_ID , 0    , 0   },
            {0   , L_ID , 0    , 0   },
            {0   , 0    , 0    , 0   },
        },
    },
    .rotation = 0,
    .position = {.x = 3, .y = 0},
};
