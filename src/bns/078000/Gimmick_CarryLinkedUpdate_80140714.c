#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Gimmick_CarryLinked_80094C4C(s32, RoomObj *, void *);

s32 Gimmick_CarryLinkedUpdate_80140714(SpawnEntry *e) {
    RoomObj *obj;
    s16 state;
    s16 kind;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    state = e->state;
    if (state != 0) {
        if (state == 1) {
            kind = obj->unk32;
            if (kind == 0x55 || kind == 0xBD) {
                Sound_PlaySEAt_80087AF8(0x9C, obj);
            }
            Gimmick_CarryLinked_80094C4C(e->unkA, obj, &e->unkE);
        }
    }
    return 0;
}
