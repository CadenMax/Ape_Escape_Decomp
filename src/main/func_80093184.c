#include "ctx.h"

typedef struct Unk93030 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk93030;

typedef struct UnkEntry93030 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} UnkEntry93030;

typedef struct Unk800EC410 {
    u8 pad[0x8228];
    UnkEntry93030 *unk8228;
} Unk800EC410;

extern Unk800EC410 D_800EC410;

s32 func_80093184(Unk93030 *arg0) {
    UnkEntry93030 *p;
    s32 temp;

    arg0->unk6 = 0;
    if (arg0->unk14 == 0) {
        p = D_800EC410.unk8228 + arg0->unk8;
        temp = p->unk2;
        if (temp == 1) {
            arg0->unk2 = temp;
        } else {
            arg0->unk2 = 0;
        }
    } else {
        arg0->unk2 = 1;
    }
    return 0;
}
