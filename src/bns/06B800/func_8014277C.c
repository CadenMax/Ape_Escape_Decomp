#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    u8 unk00[0x18];
    u16 unk18;
    u8 unk1A[0x1E];
} Entry;

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Arg0;

extern Game D_800EC410;

s32 func_8014277C(Arg0 *arg0) {
    Entry *e;

    e = &D_800EC410.roomObjs[arg0->unk4];
    e->unk18 |= 0x8000;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    return 0;
}
