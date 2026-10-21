#include "ctx.h"
#include "roommodel.h"

typedef struct Entry38 {
    char pad0[0xE];
    s16 model;                          // 0x0E RoomObj.model
    char pad10[8];
    u16 flags;                          // 0x18 RoomObj.flags
    char pad1A[0x1E];
} Entry38;

typedef struct S800F4410 {
    char pad0[0x214];
    Entry38 *roomObjs;                  // Game.roomObjs
} S800F4410;

typedef struct Struct8014 {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 timer;                          // frame counter of the sequence
    s16 unk8;
    s16 duration;                       // length of the sequence in 2-frame units
    u16 objIds01;                       // room objects 0 (high byte) and 1 (low byte) to reveal, 0xFF = none
    u16 objIds23;                       // room objects 2 and 3 to reveal (high / low byte)
    u16 objIds45;                       // room objects 4 and 5 to reveal (high / low byte)
    u16 objIds67;                       // room objects 6 and 7 to reveal (high / low byte)
    s16 interval;                       // frames between reveals / 2: duration / object count
} Struct8014;

extern RoomModel *D_800B4E24_roomModels;
extern S800F4410 D_800F4410_gameHi;

s32 Mechanism_RevealSeqInit_80141790(Struct8014 *self) {
    s16 ids[8];
    s16 i;
    s16 count;
    Entry38 *e;
    s16 id;
    u16 t;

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
        id = ids[i];
        if (id >= 0 && id != 0xFF) {
            e = D_800F4410_gameHi.roomObjs + id;
            count++;
            e->flags = (e->flags & 0xFFF0) | 1;
            t = e->model + i;
            e->model = t;
            D_800B4E24_roomModels[(s16)t].areaMask = 0;
        }
    }

    self->state = 0;
    self->timer = 0;
    self->interval = self->duration / count;
    return 0;
}
