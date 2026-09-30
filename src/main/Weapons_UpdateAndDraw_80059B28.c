#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void Weapons_Update_80059FC4(void);
extern void Weapons_Draw_80059B74(void);

void Weapons_UpdateAndDraw_80059B28(void) {
    if (!(D_800EC410_game.freezeFlags & 6)) {
        Weapons_Update_80059FC4();
    }
    Weapons_Draw_80059B74();
}
