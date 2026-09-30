#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Gimmick_CarryLinked_80094C4C(s32, RoomObj *, void *);

s32 Gimmick_CarryLinkedUpdate_80140714(SpawnEntry *arg0) {
    RoomObj *ent;
    s16 type;
    s16 kind;

    ent = &D_800EC410_game.roomObjs[arg0->roomObj];
    type = arg0->state;
    if (type != 0) {
        if (type == 1) {
            kind = ent->unk32;
            if (kind == 0x55 || kind == 0xBD) {
                Sound_PlaySEAt_80087AF8(0x9C, ent);
            }
            Gimmick_CarryLinked_80094C4C(arg0->unkA, ent, &arg0->unkE);
        }
    }
    return 0;
}
