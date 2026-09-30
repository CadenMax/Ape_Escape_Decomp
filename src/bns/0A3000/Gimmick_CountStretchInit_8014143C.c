#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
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

    obj = &D_800EC410_game.roomObjs[self->unk4];
    self->unk2 = 0;
    self->unk6 = 0;
    self->unk12 = self->unkC;
    self->unk14 = obj->sizeZ;
    idx = self->unk8;
    self->unk16 = -1;
    if (idx >= 0) {
        e = (SpawnEntry *)((u8 *)D_800EC410_game.spawnEntries + (idx * 0x18));
        e->unk6 = self->unkA;
    }
    if (obj->model > 0) {
        scale.vy = 0x1000;
        scale.vx = 0x1000;
        scale.vz = self->unk12;
        Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[obj->model].mtx);
        size = self->unk14 * self->unk12;
        if (size < 0) {
            size += 0xFFF;
        }
        obj->sizeZ = size >> 0xC;
    }
    return 0;
}
