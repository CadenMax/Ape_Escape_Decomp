#include "ctx.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Arg;

typedef struct Ent {
    u8 unk00[0x18];
    u16 unk18;
    u8 unk1A[0x18];
    s16 unk32;
    u8 unk34[4];
} Ent;

typedef struct Blk {
    u8 unk0000[0x8214];
    Ent *unk8214;
} Blk;

extern Blk D_800EC410;
extern void func_8013D94C(Ent *);

s32 func_8013D620(Arg *arg0) {
    Ent *temp_s0;

    temp_s0 = &D_800EC410.unk8214[arg0->unk4];
    temp_s0->unk18 = (u16) ((temp_s0->unk18 & 0xFFF0) | 1);
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    if (temp_s0->unk32 < ((arg0->unkA * 2) + 1)) {
        do {
            func_8013D94C(temp_s0);
        } while (temp_s0->unk32 < ((arg0->unkA * 2) + 1));
    }
    return 0;
}
