#include "ctx.h"

typedef struct {
    u8 pad0[0x812E];
    s16 unk812E;
    s16 unk8130;
    s16 unk8132;
} Unk800EC410;

extern Unk800EC410 D_800EC410;
extern s16 D_800B38A0;
extern s16 D_800B38A2;

extern void Game_Transition_8005D130(s32 a0, s32 a1, s32 a2);
extern void func_80032D58(s32 arg0, s32 arg1, s32 arg2);

s32 func_800955A4(void) {
    s16 temp;

    func_80032D58(1, D_800EC410.unk812E, 1);
    switch (D_800B38A2) {
    case 0:
        D_800B38A2 = 2;
        D_800B38A0 = 0x50;
        break;
    case 2:
        temp = D_800B38A0 - 1;
        D_800B38A0 = temp;
        if (temp < 0) {
            D_800B38A2 = 4;
        }
        break;
    case 4:
        Game_Transition_8005D130(0x14, (u16) D_800EC410.unk812E, (u16) D_800EC410.unk8132);
        break;
    }
    return 0;
}
