#include "ctx.h"

typedef struct UnkB {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ u8 unk04[0x14];
} UnkB;

typedef struct Actor {
    /* 0x00 */ u8 unk00[8];
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
} Actor;

typedef struct UnkRoot {
    /* 0x0000 */ u8 unk0000[0x812E];
    /* 0x812E */ u16 unk812E;
    /* 0x8130 */ u8 unk8130[0x8228 - 0x8130];
    /* 0x8228 */ UnkB *unk8228;
} UnkRoot;

extern UnkRoot D_800EC410;

extern s16 func_800879B8(s32, s32);
extern s32 Save_ProgressByte_8009648C(s32);
extern s32 func_800864F0(void);
extern void func_80087534(void);

s32 func_80143A1C(Actor *arg0) {
    UnkB *p;

    if ((D_800EC410.unk812E != 0x4E) ||
        (arg0->unk08 = -1,
         p = (UnkB *)((u8 *)D_800EC410.unk8228 + arg0->unk0E * sizeof(UnkB)),
         p->unk02 != 0)) {
        arg0->unk08 = func_800879B8(1, 0x91);
    }
    if (Save_ProgressByte_8009648C(0xD) == 5) {
        if (func_800864F0() < 0) {
            func_80087534();
        }
    } else {
        arg0->unk0A = func_800879B8(1, 0xB7);
        arg0->unk0C = func_800879B8(1, 0xB8);
    }
    return 0;
}
