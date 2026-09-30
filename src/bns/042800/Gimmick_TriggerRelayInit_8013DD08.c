#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void Gimmick_Trigger_8008FD10(s16, SpawnEntry *);

// // Room 0x10 gimmick init (table 0x8013E8C0, update Gimmick_TriggerRelayUpdate_8013DDD8): box mode 1; unk8 == 0 -> state 0, colFlags 0, kind axis bits cleared; else colFlags = unkA, kind axis 0x400 (unkA & 0xE) or 0x500, Gimmick_Trigger(unkC), state 2.
s32 Gimmick_TriggerRelayInit_8013DD08(SpawnEntry *e) {
    RoomObj *obj;
    u16 kind;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    if (e->unk8 == 0) {
        e->state = 0;
        obj->colFlags = 0;
        obj->kind = obj->kind & 0xF0FF;
    } else {
        kind = obj->kind & 0xF0FF;
        obj->colFlags = e->unkA;
        obj->kind = kind;
        if (e->unkA & 0xE) {
            obj->kind = kind | 0x400;
        } else {
            obj->kind = kind | 0x500;
        }
        Gimmick_Trigger_8008FD10(e->unkC, e);
        e->state = 2;
    }
    e->unk6 = 0;
    return 0;
}
