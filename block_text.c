#include <stdlib.h>   


const char *pause_block[] = {
        "🟥  🟥",
        "🟥  🟥",
        "🟥  🟥",
        "🟥  🟥",
  NULL
    };

    const char *block3[] = {
        "🟥🟥🟥",
        "    🟥",
        "🟥🟥🟥",
        "    🟥",
        "🟥🟥🟥",
        NULL
    };

    const char *block2[] = {
        "🟥🟥🟥",
        "    🟥",
        "🟥🟥🟥",
        "🟥",
        "🟥🟥🟥",
        NULL
    };

    const char *block1[] = {
        "  🟥",
        "  🟥",
        "  🟥",
        "  🟥",
        NULL
    };


const char **unpause_frames[] = {pause_block, block3, block2, block1};

    const char *title_text[] = {
        "🟥🟥🟥🟥🟥  🟥🟥🟥  🟥🟥🟥🟥🟥 🟥🟥🟥  🟥  🟥🟥🟥🟥",
        "    🟥      🟥          🟥     🟥      🟥  🟥",
        "    🟥      🟥🟥🟥      🟥     🟥      🟥  🟥🟥🟥🟥",
        "    🟥      🟥          🟥     🟥      🟥        🟥",
        "    🟥      🟥🟥🟥      🟥     🟥      🟥  🟥🟥🟥🟥",
        NULL
    };

    const char *game_over_text[] = {
        "🟥🟥🟥🟥  🟥🟥🟥🟥  🟥🟥🟥🟥🟥  🟥🟥🟥    🟥🟥🟥🟥  🟥      🟥 🟥🟥🟥  🟥🟥🟥  🟥",
        "🟥        🟥    🟥  🟥  🟥  🟥  🟥        🟥    🟥   🟥    🟥  🟥      🟥      🟥",
        "🟥  🟥🟥  🟥🟥🟥🟥  🟥  🟥  🟥  🟥🟥🟥    🟥    🟥    🟥  🟥   🟥🟥🟥  🟥      🟥",
        "🟥    🟥  🟥    🟥  🟥      🟥  🟥        🟥    🟥     🟥🟥    🟥      🟥",
        "🟥🟥🟥🟥  🟥    🟥  🟥      🟥  🟥🟥🟥    🟥🟥🟥🟥      🟥     🟥🟥🟥  🟥      🟥",
        NULL
    };

    const char *winner_text[] = {
        "🟥      🟥  🟥  🟥🟥🟥🟥  🟥🟥🟥🟥  🟥🟥🟥  🟥🟥🟥 🟥",
        "🟥      🟥  🟥  🟥    🟥  🟥    🟥  🟥      🟥     🟥",
        "🟥  🟥  🟥  🟥  🟥    🟥  🟥    🟥  🟥🟥🟥  🟥     🟥",
        "🟥  🟥  🟥  🟥  🟥    🟥  🟥    🟥  🟥      🟥",
        "🟥🟥🟥🟥🟥  🟥  🟥    🟥  🟥    🟥  🟥🟥🟥  🟥     🟥",
        NULL
    };

    const char *row_clear[] = {
        "💥💥💥💥💥💥💥💥💥💥",
        NULL
    };
