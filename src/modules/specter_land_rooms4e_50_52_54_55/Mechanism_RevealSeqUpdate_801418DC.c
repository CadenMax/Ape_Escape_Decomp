#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim801418DC {
    u8 pad0[0x06]; // 0x00
    s16 timer;                          // frame counter of the sequence
    s16 unk8; // 0x08
    s16 duration;                       // length of the sequence in 2-frame units
    u16 objIds01;                       // room objects 0 (high byte) and 1 (low byte) to reveal, 0xFF = none
    u16 objIds23;                       // room objects 2 and 3 to reveal (high / low byte)
    u16 objIds45;                       // room objects 4 and 5 to reveal (high / low byte)
    u16 objIds67;                       // room objects 6 and 7 to reveal (high / low byte)
    s16 interval;                       // frames between reveals / 2: duration / object count
} Anim801418DC;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_RevealSeqUpdate_801418DC(Anim801418DC *self) {
    s16 ids[8];
    s32 num;
    s32 den;
    RoomObj *obj;

    self->timer++;
    if (self->timer < self->duration * 2) {
        if (self->timer >= (self->interval / 2) * 2) {
            ids[0] = self->objIds01 >> 8;
            ids[1] = (u8)self->objIds01;
            ids[2] = self->objIds23 >> 8;
            ids[3] = (u8)self->objIds23;
            ids[4] = self->objIds45 >> 8;
            ids[5] = (u8)self->objIds45;
            ids[6] = self->objIds67 >> 8;
            ids[7] = (u8)self->objIds67;
            num = self->timer - (self->interval / 2) * 2;
            den = self->interval * 2;
            if ((num % den) == 0) {
                obj = &D_800EC410_game.roomObjs[ids[num / den]];
                obj->flags = (obj->flags & 0xFFF0) | 2;
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
        }
    }

    return 0;
}
