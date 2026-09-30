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
} Ctl;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySE_800878D0(s32);
extern void EventCam_Start_8004D3BC(s32);
extern void Matrix_FromScale_800147F0(SVECTOR *, void *);

s32 Gimmick_ShrinkAwayUpdate_801421E4(Ctl *arg0) {
    SVECTOR sp10;
    RoomObj *e;
    SpawnEntry *p;

    e = &D_800EC410_game.roomObjs[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        if (arg0->unk8 >= 0) {
            p = &D_800EC410_game.spawnEntries[arg0->unk8];
            if (p->state == 1) {
                arg0->unk2 = 1;
                arg0->unk6 = 0;
                Sound_PlaySE_800878D0(0xAA);
                EventCam_Start_8004D3BC(0);
                D_800EC410_game.freezeFlags = 7;
            }
        }
        break;
    case 1:
        arg0->unk6++;
        if (arg0->unk6 >= arg0->unkC) {
            if (e->model >= 0) {
                D_800B4E24_roomModels[e->model].areaMask = 0;
            }
            e->flags |= 0x8000;
            arg0->unk2 = 2;
        } else {
            sp10.vz = 0x1000;
            sp10.vx = 0x1000;
            sp10.vy = ((arg0->unkC - arg0->unk6) << 12) / arg0->unkC;
            e->sizeY = (e->unk34 * (arg0->unkC - arg0->unk6)) / arg0->unkC;
            if (e->model >= 0) {
                Matrix_FromScale_800147F0(&sp10, (MATRIX *)D_800B4E24_roomModels[e->model].mtx);
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
