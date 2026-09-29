#include "ctx.h"

typedef struct Unk800DFEC0 {
    u8 unk0[0x18];
} Unk800DFEC0;

typedef struct Big {
    u8 pad0[0x812C];
    u16 unk812C;
    u16 unk812E;
    u16 unk8130;
    u8 pad8132[0x3C];
    s16 unk816E;
    u8 pad8170[0x4];
    u8 unk8174[8];
} Big;

extern Big D_800EC410;
extern Unk800DFEC0 D_800DFEC0[];
extern u8 D_800DF8E0[][8];
extern u8 D_800DFD58[];
extern u8 D_800DFD70;

extern s32 Stage_IsTimed_80097758(void);
extern void func_800334E8(void);
extern s32 Level_FirstRoom_8009772C(s32);

s32 func_80096EEC(void) {
    s32 i;
    s32 j;
    s32 idx;

    if (Stage_IsTimed_80097758() != 0) {
        return 0;
    }
    func_800334E8();
    idx = D_800EC410.unk812E - Level_FirstRoom_8009772C(D_800EC410.unk812C);
    for (i = 0; i < 8; i++) {
        D_800DFEC0[idx].unk0[i] = D_800EC410.unk8174[i];
    }
    for (i = 0; i < D_800EC410.unk8130; i++) {
        for (j = 0; j < 8; j++) {
            D_800DF8E0[Level_FirstRoom_8009772C(D_800EC410.unk812C) + i][j] = D_800DFEC0[i].unk0[j];
        }
    }
    if (D_800EC410.unk812C >= 0x18 && D_800EC410.unk812C < 0x1E) {
        D_800DFD70 = D_800EC410.unk816E;
    } else {
        D_800DFD58[D_800EC410.unk812C] = D_800EC410.unk816E;
    }
    return 0;
}
