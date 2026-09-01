#include "ctx.h"

typedef struct Actor38 {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10[4];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 unk1A[5];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A[7];
} Actor38;

typedef struct Node20 {
    /* 0x00 */ u32 *unk00;
    /* 0x04 */ u8 pad04[0x12];
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 pad18[8];
} Node20;

typedef struct Ctrl {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
} Ctrl;

extern Actor38 *D_800EC410[];
extern Node20 *D_800B4E24;

s32 func_801422FC(Ctrl *arg0) {
    Actor38 *sp;
    s16 idx;

    sp = &D_800EC410[0x2085][arg0->unk04];
    sp->unk24 = sp->unk00;
    sp->unk26 = sp->unk02;
    sp->unk28 = sp->unk04;
    if (arg0->unk0A == 0) {
        arg0->unk02 = 0;
        arg0->unk06 = 0;
        arg0->unk08 = 0;
        idx = sp->unk0E;
        if (idx >= 0) {
            *D_800B4E24[idx].unk00 |= 0x2000;
        }
        arg0->unk0E = sp->unk06 * 2;
        arg0->unk10 = sp->unk0A + 0x200;
    } else {
        arg0->unk02 = 6;
        idx = sp->unk0E;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
        }
        sp->unk18 |= 0x8000;
    }
    return 0;
}
