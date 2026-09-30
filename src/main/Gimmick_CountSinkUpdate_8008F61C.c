#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    u16 x, y, z;
} Vec16_3_8F61C;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Arg8F61C;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 RoomObj_SurfaceSoundId_8005BBB8(s32);
extern s32 Sound_PlayLooped_800879B8(s16, s16);
extern void Sound_StopSE_80088144(s32, s16);
extern void Sound_SetSEPosVolume_80087C0C(s32, s16, s32, Vec16_3_8F61C *);

// // Gimmick update: sinks the box and model to baseY - (sum of the two linked entries' count), loop SE 0x7F while the sum is > 0 and the surface SE (RoomObj_SurfaceSoundId_8005BBB8) when it returns to 0; hides the model once the sum passes sizeY.
s32 Gimmick_CountSinkUpdate_8008F61C(Arg8F61C *arg0) {
    RoomObj *ent;
    SpawnEntry *item;
    s32 idx0;
    s32 idx1;
    s32 idx2;
    s32 idx3;
    s32 idx4;
    s32 sum;
    s32 res;

    sum = 0;
    ent = &D_800EC410_game.roomObjs[arg0->unk4];
    idx0 = arg0->unkE;
    if (idx0 >= 0) {
        item = &D_800EC410_game.spawnEntries[idx0];
        sum = item->count;
    }
    idx1 = arg0->unk10;
    if (idx1 >= 0) {
        item = &D_800EC410_game.spawnEntries[idx1];
        sum += item->count;
    }

    if (ent->sizeY < sum) {
        idx2 = ent->model;
        if (idx2 >= 0) {
            D_800B4E24_roomModels[idx2].areaMask = 0;
        }
        arg0->unk2 = 0;
    } else if (sum <= 0) {
        if (arg0->unk2 == 5) {
            res = RoomObj_SurfaceSoundId_8005BBB8(ent->surface);
            if (res >= 0) {
                Sound_PlaySEAt_80087AF8(res, ent);
            }
        }
        arg0->unk2 = 3;
    } else {
        idx3 = ent->model;
        if (idx3 >= 0) {
            D_800B4E24_roomModels[idx3].areaMask = 0xFFFF;
        }
        arg0->unk2 = 5;
    }

    if (sum > 0) {
        if (arg0->unk12 < 0) {
            arg0->unk12 = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, arg0->unk12, 0x1800, (Vec16_3_8F61C *)&ent->baseX);
        }
    } else {
        if (arg0->unk12 >= 0) {
            Sound_StopSE_80088144(0x7F, arg0->unk12);
            arg0->unk12 = -1;
        }
    }

    idx4 = ent->model;
    ent->y = ent->baseY - sum;
    if (idx4 >= 0) {
        D_800B4E24_roomModels[idx4].posY = ent->baseY - sum;
    }
    return 0;
}
