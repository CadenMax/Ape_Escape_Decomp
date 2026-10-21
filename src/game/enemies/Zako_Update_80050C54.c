#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u8 D_800E78A4_zakoMask;

extern void EnemyShots_UpdateAndDraw_80059B28(void);
extern void Zako_UpdateAll_800511C4(void);
extern void EmptyStub_8005E030(s32, s32);
extern void Zako_DrawAll_80051554(void);
extern void Zako_RunSpawners_80050B24(void);

// Driver for the minor enemies ("ZAKO" in the developer menu), called
// by Game_InGame on every non-exit frame (transitionReq != 6). Always runs the enemy shots (EnemyShots_UpdateAndDraw_80059B28); the rest is
// skipped while D_800E78A4_zakoMask (the menu's "Mask") is set: update (Zako_UpdateAll,
// unless Game.freezeFlags bit 2), draw (Zako_DrawAll) and spawn points (Zako_RunSpawners).
void Zako_Update_80050C54(void) {
    EnemyShots_UpdateAndDraw_80059B28();

    if (D_800E78A4_zakoMask == 0) {
        if (!(D_800EC410_game.freezeFlags & 4)) {
            Zako_UpdateAll_800511C4();
        }

        EmptyStub_8005E030(1, 0x10A0F0);
        Zako_DrawAll_80051554();
        Zako_RunSpawners_80050B24();
    }
}
