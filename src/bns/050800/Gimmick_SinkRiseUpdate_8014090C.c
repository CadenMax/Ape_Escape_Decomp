#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 Gimmick_SinkRiseUpdate_8014090C(SpawnEntry *arg0) {
    RoomObj *sp;

    sp = &D_800EC410_game.roomObjs[arg0->roomObj];
    switch (arg0->state) {
    case 0:
        arg0->unk6 = arg0->unk6 + arg0->unkA;
        if ((s16) arg0->unk6 > 0x1000) {
            arg0->unk6 = 0;
            arg0->state = 1;
        } else {
            sp->sizeY = sp->unk34 - (((s16) sp->unk34 * (s16) arg0->unk6) / 0x1000);
            if (sp->model >= 0) {
                D_800B4E24_roomModels[sp->model].frame = arg0->unk6;
            }
        }
        break;
    case 1:
        arg0->unk6 = arg0->unk6 + 1;
        if (arg0->unkC < (s16) arg0->unk6) {
            arg0->unk6 = 0x1000;
            arg0->state = 2;
            Sound_PlaySEAt_80087AF8(0xB4, sp);
        }
        sp->sizeY = 0;
        if (sp->model >= 0) {
            D_800B4E24_roomModels[sp->model].frame = 0x1000;
        }
        break;
    case 2:
        arg0->unk6 = arg0->unk6 - arg0->unkE;
        if ((s16) arg0->unk6 < 0) {
            arg0->unk6 = 0;
            arg0->state = 3;
        } else {
            sp->sizeY = sp->unk34 - (((s16) sp->unk34 * (s16) arg0->unk6) / 0x1000);
            if (sp->model >= 0) {
                D_800B4E24_roomModels[sp->model].frame = arg0->unk6;
            }
        }
        break;
    case 3:
        arg0->unk6 = arg0->unk6 + 1;
        if (arg0->unk10 < (s16) arg0->unk6) {
            arg0->unk6 = 0;
            arg0->state = 0;
            Sound_PlaySEAt_80087AF8(0xB5, sp);
        }
        sp->sizeY = sp->unk34;
        if (sp->model >= 0) {
            D_800B4E24_roomModels[sp->model].frame = 0;
        }
        break;
    case 4:
        break;
    }
    return 0;
}
