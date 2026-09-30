#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    u8 unk0[0x18];
    u16 unk18;
    u8 unk1A[0x1E];
} Entry;

typedef struct Arg {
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
} Arg;

extern Game D_800EC410;

s32 func_80143B14(Arg *arg0) {
    Entry *e;
    s32 t;

    e = D_800EC410.roomObjs + arg0->unk4;
    t = arg0->unk14;
    if (t == 1) {
        e->unk18 = (e->unk18 & 0xFFF0) | 2;
        arg0->unk2 = t;
    } else {
        e->unk18 = (e->unk18 & 0xFFF0) | 1;
        arg0->unk2 = 0;
    }
    return 0;
}
