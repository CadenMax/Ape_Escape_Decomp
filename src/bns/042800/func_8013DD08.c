#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410;
extern void Gimmick_Trigger_8008FD10(s16, SpawnEntry *);

s32 func_8013DD08(SpawnEntry *arg0) {
    RoomObj *e;
    u16 tmp;

    e = &D_800EC410.roomObjs[arg0->roomObj];
    e->flags = (e->flags & 0xFFF0) | 1;
    if (arg0->unk8 == 0) {
        arg0->state = 0;
        e->colFlags = 0;
        e->kind = e->kind & 0xF0FF;
    } else {
        tmp = e->kind & 0xF0FF;
        e->colFlags = arg0->unkA;
        e->kind = tmp;
        if (arg0->unkA & 0xE) {
            e->kind = tmp | 0x400;
        } else {
            e->kind = tmp | 0x500;
        }
        Gimmick_Trigger_8008FD10(arg0->unkC, arg0);
        arg0->state = 2;
    }
    arg0->unk6 = 0;
    return 0;
}
