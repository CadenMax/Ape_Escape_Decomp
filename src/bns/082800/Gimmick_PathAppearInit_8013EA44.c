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

s32 Gimmick_PathAppearInit_8013EA44(Arg8013EA44 *arg0) {
    SVECTOR scale;
    RoomObj *ent;
    SpawnEntry *ent2;
    s32 idx;
    s32 temp;

    ent = &D_800EC410_game.roomObjs[arg0->unk4];
    idx = ent->model;
    ent->flags = (ent->flags & 0xFFF0) | 1;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].areaMask = 0;
    }
    temp = arg0->unkA;
    arg0->unk6 = 0;
    if (temp < 0) {
        goto fail;
    }
    ent2 = &D_800EC410_game.spawnEntries[temp];
    if (ent2->state != 1) {
        goto fail;
    }
    idx = ent->model;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
    }
    arg0->unk2 = 3;
loop:
    if (ent->unk32 < arg0->unkC) {
        Gimmick_PathSkipNode_8013ED24(ent);
        goto loop;
    }
    if (ent->model >= 0) {
        scale.vx = 0x1000;
        scale.vy = 0x1000;
        scale.vz = 0x1000;
        Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[ent->model].mtx);
    }
    return 0;
fail:
    arg0->unk2 = 0;
    return 0;
}
