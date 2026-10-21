#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Msg {
    s16 unk0;
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 unk8;
    u16 colFlags;                       // collision flags given to the box when triggered
    s16 target;                         // spawn entry this one triggers
    s16 unkE;
} Msg;

extern Game D_800EC410_game;
extern void Mechanism_Trigger_8008FD10(s16, Msg *);

// Room 0x10 mechanism update paired with Mechanism_TriggerRelayInit_8013DD08: state 1 (set by Mechanism_Trigger) applies its colFlags field and kind axis 0x400/0x500, triggers entry target and goes to state 2; state 0 keeps colFlags 0.
s32 Mechanism_TriggerRelayUpdate_8013DDD8(Msg *e) {
    RoomObj *obj;
    s16 state;
    u16 kind;
    u16 v;

    obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + e->roomObj * 0x38);
    state = e->state;
    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                obj->colFlags = 0;
            }
        }
    } else {
        kind = obj->kind & 0xF0FF;
        obj->colFlags = e->colFlags;
        obj->kind = kind;

        if (e->colFlags & 0xE) {
            v = kind | 0x400;
        } else {
            v = kind | 0x500;
        }

        obj->kind = v;
        Mechanism_Trigger_8008FD10(e->target, e);
        e->state = 2;
    }

    return 0;
}
