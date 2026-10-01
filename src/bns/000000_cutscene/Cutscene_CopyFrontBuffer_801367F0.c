#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct801367F0_Params;

extern Game D_800EC410_game;
extern void func_80028A58(Struct801367F0_Params *arg0, s32 arg1, s32 arg2);

void Cutscene_CopyFrontBuffer_801367F0(void) {
    Struct801367F0_Params src;
    Struct801367F0_Params rect;

    rect.unk0 = 0;
    rect.unk2 = D_800EC410_game.db[D_800EC410_game.bufIdx].disp.disp.y;
    rect.unk4 = 0x180;
    rect.unk6 = 0x100;
    src = rect;
    func_80028A58(&src, 0, D_800EC410_game.db[D_800EC410_game.bufIdx ^ 1].disp.disp.y);
}
