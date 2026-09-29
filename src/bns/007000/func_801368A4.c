#include "ctx.h"

typedef struct {
    u8 unk0[8];
} Unk8;

extern Unk8 D_80136B48;
extern u8 D_800EC410[];

extern void func_80028870(void *, s32, s32, s32);
extern void func_800286EC(s32);
extern s32 Minigame_Run_80011A2C(s32);

s32 func_801368A4(void) {
    Unk8 sp10;
    u8 *p;
    s32 tmp;

    sp10 = D_80136B48;
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
    tmp = Minigame_Run_80011A2C(1);
    p = D_800EC410;
    *(s16 *)(p + 0x8128) = 3;
    return tmp * 0;
}
