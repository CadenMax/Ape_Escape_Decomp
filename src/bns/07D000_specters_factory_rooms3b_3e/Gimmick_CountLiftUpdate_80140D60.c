#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctl {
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
    s16 unk14;
    s16 unk16;
} Ctl;

extern Game D_800EC410_game;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);
extern s32 Sound_StopSE_80088144(s32, s32);
extern RoomModel *D_800B4E24_roomModels;

// A lift whose height follows another entry's count: y = baseY + unk10 * level, level capped at unkA, held unkC frames, then sinks by unkE per frame.
s32 Gimmick_CountLiftUpdate_80140D60(Ctl *e) {
    RoomObj *obj;
    SpawnEntry *pb;
    s32 count;
    u16 level;

    count = 0;
    obj = &D_800EC410_game.roomObjs[e->unk4];
    if (e->unk8 >= 0) {
        pb = &D_800EC410_game.spawnEntries[e->unk8];
        count = pb->count;
    }

    switch (e->unk2) {
    case 0:
        level = e->unk12;
        if (count < e->unk12) {
            e->unk2 = 2;
            e->unk12 = level - e->unkE;
        } else {
            e->unk12 = count;
            if (count >= e->unkA) {
                e->unk12 = e->unkA;
                e->unk2 = 1;
                e->unk6 = e->unkC;
            }
        }
        break;
    case 1:
        e->unk6 = e->unk6 - 1;
        if (e->unk6 < 0) {
            e->unk2 = 2;
        }
        break;
    case 2:
        e->unk12 = e->unk12 - e->unkE;
        if (e->unk12 < count) {
            e->unk12 = count;
            if (count >= e->unkA) {
                e->unk12 = e->unkA;
                e->unk2 = 1;
                e->unk6 = e->unkC;
            } else {
                e->unk2 = 0;
            }
        } else if (e->unk12 < 0) {
            e->unk12 = 0;
            e->unk2 = 0;
        }
        break;
    }

    if (e->unk12 > 0) {
        if (e->unk16 < 0) {
            e->unk16 = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, e->unk16, 0x1800, obj);
        }
    } else {
        if (e->unk16 >= 0) {
            Sound_StopSE_80088144(0x7F, e->unk16);
            e->unk16 = -1;
        }
    }
    obj->y = obj->baseY + (u16)e->unk10 * (u16)e->unk12;
    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posY = obj->baseY + (u16)e->unk10 * (u16)e->unk12;
    }
    return 0;
}
