#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg;

extern Game D_800EC410_game;

extern void Sound_PlaySE_800878D0(s32, RoomObj *);
extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_OpenOnCountUpdate_8013FF40(Arg *self) {
    RoomObj *obj;
    SpawnEntry *counter;
    s16 camId;

    obj = D_800EC410_game.roomObjs + self->unk4;
    switch (self->unk2) {
    case 0:
        counter = D_800EC410_game.spawnEntries + self->unkA;
        if ((counter->count >= self->unkC) && (D_800EC410_game.playerMode == 8)) {
            self->unk2 = 1;
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            obj->flags = (u16) ((obj->flags & 0xFFF0) | 2);
            self->unk2 = 2;
            Sound_PlaySE_800878D0(0x9C, obj);
            camId = self->unkE;
            if (camId > 0) {
                EventCam_Start_8004D3BC(camId - 1);
                D_800EC410_game.freezeFlags = 7;
            }
        }
        break;
    case 2:
        if (obj->unk32 >= ((self->unk8 * 2) + 1)) {
            obj->flags = (u16) ((obj->flags & 0xFFF0) | 1);
            self->unk2 = 3;
        }
        break;
    }
    return 0;
}
