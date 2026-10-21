#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Mechanism_CarryLinked_80094C4C(s32, RoomObj *, void *);

s32 Mechanism_CarryLinkedUpdate_80140714(Mechanism *e) {
    RoomObj *obj;
    s16 state;
    s16 unk32;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    state = e->state;
    if (state != 0) {
        if (state == 1) {
            unk32 = obj->unk32;
            if (unk32 == 0x55 || unk32 == 0xBD) {
                Sound_PlaySEAt_80087AF8(0x9C, obj);
            }

            Mechanism_CarryLinked_80094C4C(e->unkA, obj, &e->unkE);
        }
    }

    return 0;
}
