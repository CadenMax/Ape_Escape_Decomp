#include "ctx.h"
#include "roommodel.h"

typedef struct Ent {
    s8 pad0[0xE];
    u16 model;                          // 0x0E RoomObj.model
    s8 pad10[0x8];
    u16 flags;                          // 0x18 RoomObj.flags
    s8 pad1A[0x1E];
} Ent;

typedef struct Global {
    s8 pad0[0x214];
    Ent *roomObjs;                      // Game.roomObjs (D_800F4410_gameHi + 0x214 = 0x800EC410 + 0x8214)
} Global;

typedef struct Arg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 timer;                          // frame counter of the sequence
    s16 unk8;
    s16 duration;                       // length of the sequence in 2-frame units
    u16 objIds01;                       // room objects 0 (high byte) and 1 (low byte) to reveal, 0xFF = none
    u16 objIds23;                       // room objects 2 and 3 to reveal, 0xFF = none
    u16 objIds45;                       // room objects 4 and 5 to reveal, 0xFF = none
    u16 objIds67;                       // room objects 6 and 7 to reveal, 0xFF = none
    s16 interval;                       // reveal interval in 2-frame units (duration / object count); the first reveal comes half an interval in
} Arg;

extern RoomModel *D_800B4E24_roomModels;
extern Global D_800F4410_gameHi;

s32 Mechanism_RevealSeqInit_8014087C(Arg *self) {
    s16 ids[8];
    s16 i;
    s16 count;
    s16 idx;
    s16 model;
    Ent *e;

    ids[0] = self->objIds01 >> 8;
    ids[1] = self->objIds01 & 0xFF;
    ids[2] = self->objIds23 >> 8;
    ids[3] = self->objIds23 & 0xFF;
    ids[4] = self->objIds45 >> 8;
    ids[5] = self->objIds45 & 0xFF;
    ids[6] = self->objIds67 >> 8;
    ids[7] = self->objIds67 & 0xFF;

    i = 0;
    count = 0;

    for (; i < 8; i++) {
        idx = ids[i];
        if (idx >= 0 && idx != 0xFF) {
            e = D_800F4410_gameHi.roomObjs + idx;
            count++;
            e->flags = (e->flags & 0xFFF0) | 1;
            model = e->model + i;
            e->model = model;
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }

    self->state = 0;
    self->timer = 0;
    self->interval = self->duration / count;
    return 0;
}
