#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    u8 pad0[0x12];
    u16 unk12;
    s16 unk14;
    u8 pad16[0x22];
} Ent;

typedef struct Msg {
    s16 unk0;
    s16 state;
    s16 idx;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
} Msg;

extern Game D_800EC410;
extern void func_8008FD10(s16, Msg *);

s32 func_8013DDD8(Msg *arg0) {
    Ent *e;
    s16 st;
    u16 f;
    u16 v;

    e = (Ent *)((u8 *)D_800EC410.roomObjs + arg0->idx * 0x38);
    st = arg0->state;
    if (st != 1) {
        if (st < 2) {
            if (st == 0) {
                e->unk14 = 0;
            }
        }
    } else {
        f = e->unk12 & 0xF0FF;
        e->unk14 = arg0->unkA;
        e->unk12 = f;
        if (arg0->unkA & 0xE) {
            v = f | 0x400;
        } else {
            v = f | 0x500;
        }
        e->unk12 = v;
        func_8008FD10(arg0->unkC, arg0);
        arg0->state = 2;
    }
    return 0;
}
