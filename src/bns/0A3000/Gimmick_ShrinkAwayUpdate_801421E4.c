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

s32 Gimmick_ShrinkAwayUpdate_801421E4(Ctl *self) {
    SVECTOR scale;
    RoomObj *obj;
    SpawnEntry *e;

    obj = &D_800EC410_game.roomObjs[self->unk4];
    switch (self->unk2) {
    case 0:
        if (self->unk8 >= 0) {
            e = &D_800EC410_game.spawnEntries[self->unk8];
            if (e->state == 1) {
                self->unk2 = 1;
                self->unk6 = 0;
                Sound_PlaySE_800878D0(0xAA);
                EventCam_Start_8004D3BC(0);
                D_800EC410_game.freezeFlags = 7;
            }
        }
        break;
    case 1:
        self->unk6++;
        if (self->unk6 >= self->unkC) {
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }
            obj->flags |= 0x8000;
            self->unk2 = 2;
        } else {
            scale.vz = 0x1000;
            scale.vx = 0x1000;
            scale.vy = ((self->unkC - self->unk6) << 12) / self->unkC;
            obj->sizeY = (obj->unk34 * (self->unkC - self->unk6)) / self->unkC;
            if (obj->model >= 0) {
                Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[obj->model].mtx);
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
