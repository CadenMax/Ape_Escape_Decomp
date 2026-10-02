#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 state;
    s16 idx;
    s16 timer;
    s16 unk8;
    s16 unkA;                           // probably the wobble length in frames; the code also uses it as the first room model index (rotated by +angle), so the two roles share one slot
    s16 model2;                         // room model wobbled the opposite way (-angle), < 0 = none
    s16 unkE;
} Actor;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Camera_Shake_80048A20(s32);
extern void Zako_TriggerGenerator_80052D0C(s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 func_8002FB70(s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);

s32 Gimmick_WobbleOnHitUpdate_80143FA8(Actor *self) {
    MATRIX mtx;
    SVECTOR rot;
    RoomObj *obj;
    s32 angle;
    s32 val;

    angle = 0;
    obj = &D_800EC410_game.roomObjs[self->idx];

    switch (self->state) {
    case 0:
        if (obj->contact >= 0) {
            self->state = 1;
            self->timer = self->unkA;
            Camera_Shake_80048A20(0);
            Zako_TriggerGenerator_80052D0C(1);
            Sound_PlaySEAt_80087AF8(0xAF, obj);
        }
        break;
    case 1:
        self->timer = self->timer - 1;
        if (self->timer < 0) {
            self->state = 0;
            self->timer = 0;
        }
        if (self->timer * 2 == self->unkA) {
            Sound_PlaySEAt_80087AF8(0xAF, obj);
        }
        val = (-(self->timer << 9) / self->unkA) * func_8002FB70((self->timer << 13) / self->unkA);
        angle = val / 0x1000;
        break;
    }

    if (self->unkA >= 0) {
        rot.vy = 0;
        rot.vz = 0;
        rot.vx = angle;
        func_8002FCE0(&rot, &mtx);
        *(MATRIX *)D_800B4E24_roomModels[self->unkA].rotOrMtx = mtx;
    }
    if (self->model2 >= 0) {
        rot.vy = 0;
        rot.vz = 0;
        rot.vx = -angle;
        func_8002FCE0(&rot, &mtx);
        *(MATRIX *)D_800B4E24_roomModels[self->model2].rotOrMtx = mtx;
    }
    return 0;
}
