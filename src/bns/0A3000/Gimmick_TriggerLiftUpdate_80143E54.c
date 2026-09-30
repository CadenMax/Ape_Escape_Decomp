#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Sound_StopSE_80088144(s32, s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Gimmick_CarryLinked_80094C4C(s32, RoomObj *, s16 *);

// // The loop is started as SE 0xC1 but stopped as SE 0xBF.
s32 Gimmick_TriggerLiftUpdate_80143E54(SpawnEntry *arg0) {
    RoomObj *ent;
    s16 mode;

    ent = &D_800EC410_game.roomObjs[arg0->roomObj];
    mode = arg0->state;
    if (mode == 1) {
        goto case1;
    }
    if (mode < 2) {
        goto ret;
    }
    if (mode == 2) {
        goto case2;
    }
    goto ret;

case1:
    ent->y -= arg0->unkC;
    if (ent->y < ent->baseY + arg0->unkA) {
        ent->y = ent->baseY + arg0->unkA;
        if (arg0->count >= 0) {
            Sound_PlaySEAt_80087AF8(0xC1, ent);
            Sound_StopSE_80088144(0xBF, arg0->count);
            arg0->count = -1;
        }
        goto tail;
    }
    goto shared;

case2:
    ent->y += arg0->unkE;
    if (ent->baseY < ent->y) {
        ent->y = ent->baseY;
        if (arg0->count >= 0) {
            Sound_PlaySEAt_80087AF8(0xC1, ent);
            Sound_StopSE_80088144(0xBF, arg0->count);
            arg0->count = -1;
        }
        goto tail;
    }

shared:
    if (arg0->count < 0) {
        arg0->count = Sound_PlayLooped_800879B8(0, 0xC1);
    }

tail:
    if (ent->model >= 0) {
        D_800B4E24_roomModels[ent->model].posY = ent->y;
    }
    if (arg0->unk8 >= 0) {
        Gimmick_CarryLinked_80094C4C(arg0->unk8, ent, &arg0->unk10);
    }

ret:
    return 0;
}
