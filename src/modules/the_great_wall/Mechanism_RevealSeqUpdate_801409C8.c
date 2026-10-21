#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Thing {
    char pad0[6];
    u16 timer;                          // frame counter of the sequence
    char pad8[2];
    s16 duration;                       // length of the sequence in 2-frame units
    u16 objIds01;                       // room objects 0 (high byte) and 1 (low byte) to reveal, 0xFF = none
    u16 objIds23;                       // room objects 2 and 3 to reveal, 0xFF = none
    u16 objIds45;                       // room objects 4 and 5 to reveal, 0xFF = none
    u16 objIds67;                       // room objects 6 and 7 to reveal, 0xFF = none
    u16 interval;                       // reveal interval in 2-frame units (duration / object count); the first reveal comes half an interval in
} Thing;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_RevealSeqUpdate_801409C8(Thing *self) {
    s16 ids[8];
    s32 elapsed;
    s32 interval;
    RoomObj *obj;

    self->timer = self->timer + 1;
    if ((s16)self->timer < (s16)self->duration * 2) {
        if ((s16)self->timer >= ((s16)self->interval / 2) * 2) {
            ids[0] = self->objIds01 >> 8;
            ids[1] = (u8)self->objIds01;
            ids[2] = self->objIds23 >> 8;
            ids[3] = (u8)self->objIds23;
            ids[4] = self->objIds45 >> 8;
            ids[5] = (u8)self->objIds45;
            ids[6] = self->objIds67 >> 8;
            ids[7] = (u8)self->objIds67;
            elapsed = (s16)self->timer - ((s16)self->interval / 2) * 2;
            interval = (s16)self->interval * 2;
            if ((elapsed % interval) == 0) {
                obj = &D_800EC410_game.roomObjs[ids[elapsed / interval]];
                obj->flags = (obj->flags & 0xFFF0) | 2;
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
        }
    }

    return 0;
}
