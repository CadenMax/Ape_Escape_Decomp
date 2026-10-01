#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg8013EA44;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Gimmick_PathSkipNode_8013ED24(RoomObj *);
extern void Matrix_FromScale_800147F0(SVECTOR *, void *);

s32 Gimmick_PathAppearInit_8013EA44(Arg8013EA44 *g) {
    SVECTOR scale;
    RoomObj *obj;
    SpawnEntry *e;
    s32 idx;
    s32 slot;

    obj = &D_800EC410_game.roomObjs[g->unk4];
    idx = obj->model;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].areaMask = 0;
    }
    slot = g->unkA;
    g->unk6 = 0;
    if (slot < 0) {
        goto fail;
    }
    e = &D_800EC410_game.spawnEntries[slot];
    if (e->state != 1) {
        goto fail;
    }
    idx = obj->model;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
    }
    g->unk2 = 3;
loop:
    if (obj->unk32 < g->unkC) {
        Gimmick_PathSkipNode_8013ED24(obj);
        goto loop;
    }
    if (obj->model >= 0) {
        scale.vx = 0x1000;
        scale.vy = 0x1000;
        scale.vz = 0x1000;
        Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[obj->model].mtx);
    }
    return 0;
fail:
    g->unk2 = 0;
    return 0;
}
