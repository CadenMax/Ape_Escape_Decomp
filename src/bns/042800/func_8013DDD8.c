#include "ctx.h"
#include "game.h"
#include "roomobj.h"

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

extern Game D_800EC410_game;
extern void Gimmick_Trigger_8008FD10(s16, Msg *);

// // Room 0x10 gimmick update paired with func_8013DD08: state 1 (set by Gimmick_Trigger) applies colFlags = unkA and kind axis 0x400/0x500, triggers entry unkC and goes to state 2; state 0 keeps colFlags 0.
s32 func_8013DDD8(Msg *arg0) {
    RoomObj *e;
    s16 st;
    u16 f;
    u16 v;

    e = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + arg0->idx * 0x38);
    st = arg0->state;
    if (st != 1) {
        if (st < 2) {
            if (st == 0) {
                e->colFlags = 0;
            }
        }
    } else {
        f = e->kind & 0xF0FF;
        e->colFlags = arg0->unkA;
        e->kind = f;
        if (arg0->unkA & 0xE) {
            v = f | 0x400;
        } else {
            v = f | 0x500;
        }
        e->kind = v;
        Gimmick_Trigger_8008FD10(arg0->unkC, arg0);
        arg0->state = 2;
    }
    return 0;
}
