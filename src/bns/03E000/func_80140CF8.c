#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    s16 unk0;
    u16 unk2;
    u8 pad4[0x14];
    u16 unk18;
    u8 pad1A[0xC];
    u16 unk26;
    u8 pad28[0x10];
} Entry;

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[0xC];
    s16 unk14;
} Arg0;

extern Game D_800EC410;

s32 func_80140CF8(Arg0 *arg0) {
    Entry *e = &D_800EC410.roomObjs[arg0->unk4];

    e->unk18 = (e->unk18 & 0xFFF0) | 1;
    e->unk26 = e->unk2;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk14 = 0;
    return 0;
}
