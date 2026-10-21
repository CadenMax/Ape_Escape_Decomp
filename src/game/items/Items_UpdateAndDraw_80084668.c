#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void Items_Update_80083D88(void);
extern void Items_Draw_8008442C(void);

void Items_UpdateAndDraw_80084668(void) {
    if (D_800EC410_game.freezeFlags == 0) {
        Items_Update_80083D88();
    }

    Items_Draw_8008442C();
}
