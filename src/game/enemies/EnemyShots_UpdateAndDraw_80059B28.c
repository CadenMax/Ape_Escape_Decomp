#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void EnemyShots_Update_80059FC4(void);
extern void EnemyShots_Draw_80059B74(void);

void EnemyShots_UpdateAndDraw_80059B28(void) {
    if (!(D_800EC410_game.freezeFlags & 6)) {
        EnemyShots_Update_80059FC4();
    }

    EnemyShots_Draw_80059B74();
}
