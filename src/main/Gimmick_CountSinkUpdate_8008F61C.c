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
    RoomObj *obj;
    SpawnEntry *e;
    s32 idx0;
    s32 idx1;
    s32 idx2;
    s32 idx3;
    s32 idx4;
    s32 sum;
    s32 sfx;

    sum = 0;
    obj = &D_800EC410_game.roomObjs[arg0->unk4];
    idx0 = arg0->unkE;
    if (idx0 >= 0) {
        e = &D_800EC410_game.spawnEntries[idx0];
        sum = e->count;
    }
    idx1 = arg0->unk10;
    if (idx1 >= 0) {
        e = &D_800EC410_game.spawnEntries[idx1];
        sum += e->count;
    }

    if (obj->sizeY < sum) {
        idx2 = obj->model;
        if (idx2 >= 0) {
            D_800B4E24_roomModels[idx2].areaMask = 0;
        }
        arg0->unk2 = 0;
    } else if (sum <= 0) {
        if (arg0->unk2 == 5) {
            sfx = RoomObj_SurfaceSoundId_8005BBB8(obj->surface);
            if (sfx >= 0) {
                Sound_PlaySEAt_80087AF8(sfx, obj);
            }
        }
        arg0->unk2 = 3;
    } else {
        idx3 = obj->model;
        if (idx3 >= 0) {
            D_800B4E24_roomModels[idx3].areaMask = 0xFFFF;
        }
        arg0->unk2 = 5;
    }

    if (sum > 0) {
        if (arg0->unk12 < 0) {
            arg0->unk12 = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, arg0->unk12, 0x1800, (Vec16_3_8F61C *)&obj->baseX);
        }
    } else {
        if (arg0->unk12 >= 0) {
            Sound_StopSE_80088144(0x7F, arg0->unk12);
            arg0->unk12 = -1;
        }
    }

    idx4 = obj->model;
    obj->y = obj->baseY - sum;
    if (idx4 >= 0) {
        D_800B4E24_roomModels[idx4].posY = obj->baseY - sum;
    }
    return 0;
}
