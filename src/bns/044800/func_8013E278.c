#include "ctx.h"

typedef struct Entry {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u8 pad16[0x22];
} Entry;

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

typedef struct UnkGlobal {
    u8 pad0[0x8214];
    Entry *unk8214;
} UnkGlobal;

typedef struct { u8 pad[0x24]; s32 unk24; s32 unk28; s32 unk2C; } Camera;
extern Camera D_800EC2A0_player;
extern UnkGlobal D_800EC410;
extern void Sound_PlaySEAt_80087AF8(s32, Entry *);
extern s16 func_80092404(Arg0 *, Entry *);
extern void func_80091CE4(s32, s32, s32);

s32 func_8013E278(Arg0 *arg0) {
    Entry *e;
    s32 state;

    e = D_800EC410.unk8214 + arg0->unk4;
    switch (arg0->unk2) {
    case 0:
        arg0->unk16 -= arg0->unk14;
        if (arg0->unk16 < 0) {
            arg0->unk16 = 0;
            arg0->unk2 = 1;
            arg0->unk6 = 0;
        }
        break;
    case 1:
        arg0->unk6++;
        if (arg0->unk12 < arg0->unk6) {
            arg0->unk2 = 2;
            if (D_800EC2A0_player.unk24 >= 0 || D_800EC2A0_player.unk2C < -0x7FF) {
                Sound_PlaySEAt_80087AF8(0xB2, e);
            }
        }
        break;
    case 2:
        arg0->unk16 += arg0->unkE;
        if (arg0->unkA < arg0->unk16) {
            arg0->unk16 = arg0->unkA;
            arg0->unk2 = 0;
        }
        break;
    }

done:
    e->unk10 = func_80092404(arg0, e);
    if (arg0->unkA / 2 < arg0->unk16) {
        e->unk14 = 0xE;
    } else {
        e->unk14 = 6;
    }
    func_80091CE4(3, arg0->unkC, arg0->unk16);
    return 0;
}
