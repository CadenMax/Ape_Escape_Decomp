#include "ctx.h"

typedef struct Sub38 {
    /* 0x00 */ s8 pad0[0xA];
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s8 pad10[0x28];
} Sub38;

typedef struct Sub18 {
    /* 0x00 */ s8 pad0[6];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s8 pad8[0x10];
} Sub18;

typedef struct Sub20 {
    /* 0x00 */ s8 pad0[0x1C];
    /* 0x1C */ void *unk1C;
} Sub20;

typedef struct Arg0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Arg0;

typedef struct Glob {
    /* 0x0000 */ s8 pad0[0x8214];
    /* 0x8214 */ Sub38 *unk8214;
    /* 0x8218 */ s8 pad8218[0x10];
    /* 0x8228 */ Sub18 *unk8228;
} Glob;

extern Glob D_800EC410;
extern Sub20 *D_800B4E24;

extern void func_800147F0(SVECTOR *, void *);

s32 func_8014143C(Arg0 *arg0) {
    SVECTOR sp10;
    Sub38 *temp_s1;
    Sub18 *temp_v1;
    s32 temp_a0;
    s32 var_v0;

    temp_s1 = &D_800EC410.unk8214[arg0->unk4];
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk12 = arg0->unkC;
    arg0->unk14 = temp_s1->unkA;
    temp_a0 = arg0->unk8;
    arg0->unk16 = -1;
    if (temp_a0 >= 0) {
        temp_v1 = (Sub18 *)((u8 *)D_800EC410.unk8228 + (temp_a0 * 0x18));
        temp_v1->unk6 = arg0->unkA;
    }
    if (temp_s1->unkE > 0) {
        sp10.vy = 0x1000;
        sp10.vx = 0x1000;
        sp10.vz = arg0->unk12;
        func_800147F0(&sp10, D_800B4E24[temp_s1->unkE].unk1C);
        var_v0 = arg0->unk14 * arg0->unk12;
        if (var_v0 < 0) {
            var_v0 += 0xFFF;
        }
        temp_s1->unkA = var_v0 >> 0xC;
    }
    return 0;
}
