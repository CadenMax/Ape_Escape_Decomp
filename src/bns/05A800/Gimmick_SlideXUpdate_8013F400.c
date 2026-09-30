#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct EntityA {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 scale;
    s16 step;
    s16 limit;
} EntityA;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void Sound_PlaySE_800878D0(s32);

s32 Gimmick_SlideXUpdate_8013F400(EntityA *arg0) {
    RoomObj *sp;
    SpawnEntry *cp;
    s16 t;

    sp = &D_800EC410_game.roomObjs[arg0->unk4];
    switch (arg0->state) {
    case 0:
        cp = &D_800EC410_game.spawnEntries[arg0->unk8];
        if (cp->state == 1) {
            arg0->state = 1;
            arg0->unk6 = 0;
        }
        break;
    case 1:
        if (arg0->unk6 % (arg0->limit / 4) == 0) {
            Sound_PlaySE_800878D0(0xAE);
        }
        arg0->unk6 += arg0->step;
        if (arg0->limit < arg0->unk6) {
            arg0->state = 2;
            arg0->unk6 = arg0->limit;
        }
        t = sp->baseX + arg0->scale * (u16)arg0->unk6;
        sp->x = t;
        if (sp->model >= 0) {
            D_800B4E24_roomModels[sp->model].posX = t;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
