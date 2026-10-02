#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 plusEntry;                      // spawn entry whose count pushes the object toward -z (-1 = none)
    s16 minusEntry;                     // spawn entry whose count is subtracted (-1 = none)
    s16 limit;                          // largest offset either way
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 loopSE;                         // handle of loop SE 0x7F while moved, -1 = none (the SpawnEntry.count slot)
} Arg0;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);
extern void Sound_StopSE_80088144(s32, s32);

s32 Gimmick_CountSlideZUpdate_80140CB4(Arg0 *self) {
    RoomObj *obj;
    SpawnEntry *n;
    s32 val;
    s32 c;

    val = 0;
    obj = &D_800EC410_game.roomObjs[self->roomObj];
    if (self->plusEntry >= 0) {
        n = &D_800EC410_game.gimmickEntries[self->plusEntry];
        val = n->count;
    }
    if (self->minusEntry >= 0) {
        n = &D_800EC410_game.gimmickEntries[self->minusEntry];
        val -= n->count;
    }
    c = self->limit;
    if (val > c) {
        val = c;
    } else if (val < -c) {
        val = -c;
    }
    if (val != 0) {
        if (self->loopSE < 0) {
            self->loopSE = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, self->loopSE, 0x1000, obj);
        }
    } else if (self->loopSE >= 0) {
        Sound_StopSE_80088144(0x7F, self->loopSE);
        self->loopSE = -1;
    }
    obj->z = obj->baseZ - val;
    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posZ = obj->baseZ - val;
    }
    return 0;
}
