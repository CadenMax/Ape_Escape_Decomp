#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x;                              // RECT.x
    s16 y;                              // RECT.y
    s16 w;                              // RECT.w
    s16 h;                              // RECT.h
} Struct801367F0_Params;

extern Game D_800EC410_game;
extern void func_80028A58(Struct801367F0_Params *arg0, s32 arg1, s32 arg2);

void Cutscene_CopyFrontBuffer_801367F0(void) {
    Struct801367F0_Params src;
    Struct801367F0_Params rect;

    rect.x = 0;
    rect.y = D_800EC410_game.db[D_800EC410_game.bufIdx].disp.disp.y;
    rect.w = 0x180;
    rect.h = 0x100;
    src = rect;
    func_80028A58(&src, 0, D_800EC410_game.db[D_800EC410_game.bufIdx ^ 1].disp.disp.y);
}
