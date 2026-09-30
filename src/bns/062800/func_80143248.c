#include "ctx.h"
#include "game.h"

typedef struct Arg0 {
    s8 pad0[4];
    s16 unk4;
    s16 unk6;
    u16 unk8;
} Arg0;

typedef struct RoomObj {
    s8 pad0[0xC];
    s16 unkC;
    s8 padE[4];
    u16 unk12;
    s8 pad14[4];
    u16 unk18;
    s8 pad1A[2];
    s16 unk1C;
    s8 pad1E[0xE];
    s16 unk2C;
    s8 pad2E[8];
    s16 unk36;
} Ent;

extern Game D_800EC410;
extern s16 D_800AFB00;

s32 func_80143248(Arg0 *arg0) {
    Ent *e;
    s32 t;
    u16 v;

    e = &D_800EC410.roomObjs[arg0->unk4];
    if (D_800AFB00 != 0) {
        t = e->unkC * 2;
        v = arg0->unk8;
        e->unk1C = 2;
        e->unk36 = 0;
        e->unk2C = v;
        e->unk12 |= 0x103;
        e->unk18 = (e->unk18 & 0xFFF0) | 2;
        e->unkC = t / 360;
    }
    return 0;
}
