#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[8];
    s16 unkE;
    s16 unk10;
} UnkA80091678;

typedef struct {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x10];
    s16 unk16;
} UnkB80091678;

typedef struct {
    u8 pad0[0x12];
    u16 unk12;
    u8 pad14[0xC];
} UnkC80091678;

typedef struct {
    u8 pad0[0x8298];
    u16 unk8298;
} UnkEC410;

extern UnkEC410 D_800EC410;
extern UnkC80091678 *D_800B4E24;
extern s32 func_80043420(s32 arg0, s32 arg1, s32 arg2);

s32 func_80091678(UnkA80091678 *arg0, UnkB80091678 *arg1) {
    s32 res;
    s32 idx;

    D_800EC410.unk8298 = arg1->unk4;
    res = func_80043420(arg0->unk0, arg0->unk2 + arg1->unk16 + 8, arg0->unk4);
    if (res < arg0->unk2 + arg1->unk16 + 8) {
        arg1->unk16 = 0;
        idx = arg0->unkE;
        arg0->unk2 = res;
        if (idx >= 0) {
            D_800B4E24[idx].unk12 = res;
        }
    } else {
        arg1->unk16 += 8;
        idx = arg0->unkE;
        arg0->unk2 += arg1->unk16;
        if (idx >= 0) {
            D_800B4E24[idx].unk12 += arg1->unk16;
        }
    }
    return 0;
}
