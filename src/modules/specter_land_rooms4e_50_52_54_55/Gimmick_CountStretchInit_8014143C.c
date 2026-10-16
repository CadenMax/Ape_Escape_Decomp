#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0; // 0x00
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6; // 0x06
    s16 countEntry;                     // spawn entry whose count drives the z scale (-1 = none)
    s16 scaleMax;                       // largest z scale; reaching it starts the hold
    s16 scaleMin;                       // smallest (rest) z scale
    s16 unkE; // 0x0E
    s16 unk10; // 0x10
    s16 scaleZ;                         // current z scale (0x1000 = 1)
    s16 baseSizeZ;                      // the object's sizeZ at scale 1
    s16 loopSE;                         // handle of loop SE 0x7F, -1 = none (the SpawnEntry.unk16 slot)
} Arg0;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Matrix_FromScale_800147F0(SVECTOR *, void *);

s32 Gimmick_CountStretchInit_8014143C(Arg0 *self) {
    SVECTOR scale;
    RoomObj *obj;
    SpawnEntry *e;
    s32 idx;
    s32 size;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    self->state = 0;
    self->unk6 = 0;
    self->scaleZ = self->scaleMin;
    self->baseSizeZ = obj->sizeZ;
    idx = self->countEntry;
    self->loopSE = -1;
    if (idx >= 0) {
        e = (SpawnEntry *)((u8 *)D_800EC410_game.gimmickEntries + (idx * 0x18));
        e->unk6 = self->scaleMax;
    }
    if (obj->model > 0) {
        scale.vy = 0x1000;
        scale.vx = 0x1000;
        scale.vz = self->scaleZ;
        Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
        size = self->baseSizeZ * self->scaleZ;
        if (size < 0) {
            size += 0xFFF;
        }
        obj->sizeZ = size >> 0xC;
    }
    return 0;
}
