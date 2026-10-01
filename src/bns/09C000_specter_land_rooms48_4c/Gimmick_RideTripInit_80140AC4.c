#include "ctx.h"
#include "specterride.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Node;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern RideSndLoop D_801434C0_rideLoopSE_50AD;
extern RideSndLoop D_801434C4_rideLoopSE_50AE;

extern void func_8002FCE0(SVECTOR *, void *);
extern s16 Sound_PlayLoopedTracked_80088590(s32, s32);

s32 Gimmick_RideTripInit_80140AC4(SpawnEntry *self) {
    SVECTOR rot;
    RoomObj *obj;
    Node *node;
    s32 i;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    self->unk6 = 0;
    if (D_800EC410_game.entrance == 0) {
        D_801434C0_rideLoopSE_50AD.handle = -1;
        D_801434C0_rideLoopSE_50AD.active = 0;
        D_801434C4_rideLoopSE_50AE.handle = -1;
        D_801434C4_rideLoopSE_50AE.active = 0;
        obj->flags = (obj->flags & 0xFFF0) | 1;
        self->state = 0;
        i = 0;
        self->unkC = obj->unk22;
        if (self->unkA > 0) {
            do {
                node = &((Node *)D_800EC410_game.pathNodes)[obj->unk22];
                obj->unk22 = node->unkE;
                i++;
            } while (i < self->unkA);
        }
        D_800B4E24_roomModels[obj->model].posX = node->unk0;
        D_800B4E24_roomModels[obj->model].posY = node->unk2;
        D_800B4E24_roomModels[obj->model].posZ = node->unk4;
        obj->x = node->unk0;
        obj->y = node->unk2;
        obj->z = node->unk4;
        rot.vx = -(node->unk6 << 12) / 36000;
        rot.vy = -(node->unk8 << 12) / 36000;
        rot.vz = -(node->unkA << 12) / 36000;
        func_8002FCE0(&rot, (MATRIX *)D_800B4E24_roomModels[obj->model].mtx);
    } else {
        self->state = 2;
        obj->unk22 = self->unkC;
        D_800EC410_game.playerMode = 2;
        if (D_801434C0_rideLoopSE_50AD.handle < 0) {
            D_801434C0_rideLoopSE_50AD.handle = Sound_PlayLoopedTracked_80088590(0, 0x50AD);
            D_801434C0_rideLoopSE_50AD.active = 1;
        }
        if (D_801434C4_rideLoopSE_50AE.handle < 0) {
            D_801434C4_rideLoopSE_50AE.handle = Sound_PlayLoopedTracked_80088590(0, 0x50AE);
            D_801434C4_rideLoopSE_50AE.active = 1;
        }
    }
    return 0;
}
