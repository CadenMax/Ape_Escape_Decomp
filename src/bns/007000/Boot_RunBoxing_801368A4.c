#include "ctx.h"
#include "game.h"

typedef struct {
    u8 unk0[8];
} Unk8;

extern Unk8 D_80136B48_boxingClearRect;
extern Game D_800EC410_game;

extern void func_80028870(void *, s32, s32, s32);
extern void func_800286EC(s32);
extern s32 Minigame_Run_80011A2C(s32);

s32 Boot_RunBoxing_801368A4(void) {
    Unk8 rect;
    Game *p;
    s32 tmp;

    rect = D_80136B48_boxingClearRect;
    func_80028870(&rect, 0, 0, 0);
    func_800286EC(0);
    tmp = Minigame_Run_80011A2C(1);
    p = &D_800EC410_game;
    p->gameMode = 3;
    return tmp * 0;
}
