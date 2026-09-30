#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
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
} Arg0;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);
extern void Sound_StopSE_80088144(s32, s32);

s32 Gimmick_CountSlideZUpdate_80140CB4(Arg0 *arg0) {
    RoomObj *obj;
    SpawnEntry *n;
    s32 val;
    s32 c;

    val = 0;
    obj = &D_800EC410_game.roomObjs[arg0->unk4];
    if (arg0->unk8 >= 0) {
        n = &D_800EC410_game.spawnEntries[arg0->unk8];
        val = n->count;
    }
    if (arg0->unkA >= 0) {
        n = &D_800EC410_game.spawnEntries[arg0->unkA];
        val -= n->count;
    }
    c = arg0->unkC;
    if (val > c) {
        val = c;
    } else if (val < -c) {
        val = -c;
    }
    if (val != 0) {
        if (arg0->unk16 < 0) {
            arg0->unk16 = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, arg0->unk16, 0x1000, obj);
        }
    } else if (arg0->unk16 >= 0) {
        Sound_StopSE_80088144(0x7F, arg0->unk16);
        arg0->unk16 = -1;
    }
    obj->z = obj->baseZ - val;
    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posZ = obj->baseZ - val;
    }
    return 0;
}
