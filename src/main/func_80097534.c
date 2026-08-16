#include "ctx.h"

typedef struct {
    u8 unk0[0x7A];
    u8 unk7A;
    u8 unk7B[0x250 - 0x7B];
} UnkE55C0;

typedef struct {
    u8 unk0[0x812E];
    u16 unk812E;
} UnkEC410;

extern UnkE55C0 D_800E55C0[8];
extern UnkEC410 D_800EC410;
extern u16 D_800E00A0[];

extern s32 func_80010CC0(s32);
extern s32 func_8009772C(s32);

s32 func_80097534(s32 *arg0) {
    s32 count;
    s32 i;
    s16 idx;

    count = 0;
    for (i = 0; i < 8; i++) {
        if ((u32) (D_800E55C0[i].unk7A - 2) < 2U) {
            count++;
        }
    }
    *arg0 = count;
    idx = D_800EC410.unk812E - func_8009772C(func_80010CC0(D_800EC410.unk812E));
    return count >= (s32) D_800E00A0[idx];
}
