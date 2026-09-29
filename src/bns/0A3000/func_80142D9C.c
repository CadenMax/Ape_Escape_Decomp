#include "ctx.h"

typedef struct Entry18 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Entry18;

typedef struct Entry38 {
    s32 unk0[6];
    u16 unk18;
    u16 unk1A;
    s32 unk1C[7];
} Entry38;

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Actor;

typedef struct Ctx {
    u8 pad[0x8214];
    Entry38 *unk8214;
    s32 unk8218;
    s32 unk821C;
    s32 unk8220;
    s32 unk8224;
    Entry18 *unk8228;
} Ctx;

extern Ctx D_800EC410;
extern s32 Save_ProgressByte_8009648C(s32);

s32 func_80142D9C(Actor *arg0) {
    Entry18 *e;
    Entry38 *f;

    e = &D_800EC410.unk8228[arg0->unk8];
    if ((e->unk2 == 1) || (Save_ProgressByte_8009648C(0xD) == 5)) {
        arg0->unk2 = 2;
        e = &D_800EC410.unk8228[arg0->unkC];
        e->unk2 = 0;
    } else {
        arg0->unk2 = 0;
        e = &D_800EC410.unk8228[arg0->unkC];
        e->unk2 = 3;
    }
    f = &D_800EC410.unk8214[e->unk4];
    f->unk18 |= 0x8000;
    arg0->unk6 = -1;
    return 0;
}
