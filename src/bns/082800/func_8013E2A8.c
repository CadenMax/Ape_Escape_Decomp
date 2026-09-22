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
    u8 pad[0x2A];
    s16 unk2A;
    u8 pad2C[0xC];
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
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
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
extern s16 func_800879B8(s32, s32);

s32 func_8013E2A8(Actor *arg0) {
    Entry18 *e = &D_800EC410.unk8228[arg0->unk8];
    Entry38 *f;

    if (e->unk2 != 0) {
        arg0->unk2 = 2;
        f = &D_800EC410.unk8214[arg0->unk4];
        f->unk2A = arg0->unkA;
        f = &D_800EC410.unk8214[arg0->unk4 + 1];
        f->unk2A = arg0->unkA;
    } else {
        arg0->unk2 = 0;
        f = &D_800EC410.unk8214[arg0->unk4];
        arg0->unk14 = f->unk2A;
        arg0->unk16 = D_800EC410.unk8214[arg0->unk4 + 1].unk2A;
        arg0->unk12 = func_800879B8(0, 0xB4);
    }
    arg0->unk6 = 0;
    return 0;
}
