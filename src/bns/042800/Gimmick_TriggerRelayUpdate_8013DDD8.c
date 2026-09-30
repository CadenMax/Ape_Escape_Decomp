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

// // Room 0x10 gimmick update paired with Gimmick_TriggerRelayInit_8013DD08: state 1 (set by Gimmick_Trigger) applies colFlags = unkA and kind axis 0x400/0x500, triggers entry unkC and goes to state 2; state 0 keeps colFlags 0.
s32 Gimmick_TriggerRelayUpdate_8013DDD8(Msg *e) {
    RoomObj *obj;
    s16 state;
    u16 kind;
    u16 v;

    obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + e->idx * 0x38);
    state = e->state;
    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                obj->colFlags = 0;
            }
        }
    } else {
        kind = obj->kind & 0xF0FF;
        obj->colFlags = e->unkA;
        obj->kind = kind;
        if (e->unkA & 0xE) {
            v = kind | 0x400;
        } else {
            v = kind | 0x500;
        }
        obj->kind = v;
        Gimmick_Trigger_8008FD10(e->unkC, e);
        e->state = 2;
    }
    return 0;
}
