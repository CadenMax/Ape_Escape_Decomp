#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s8 pad0[4];
    s16 unk4;
    s16 unk6;
    u16 unk8;
} Arg0;

extern Game D_800EC410;
extern s16 D_800AFB00;

s32 func_80143248(Arg0 *arg0) {
    RoomObj *e;
    s32 t;
    u16 v;

    e = &D_800EC410.roomObjs[arg0->unk4];
    if (D_800AFB00 != 0) {
        t = e->unkC * 2;
        v = arg0->unk8;
        e->unk1C = 2;
        e->unk36 = 0;
        e->unk2C = v;
        e->kind |= 0x103;
        e->flags = (e->flags & 0xFFF0) | 2;
        e->unkC = t / 360;
    }
    return 0;
}
