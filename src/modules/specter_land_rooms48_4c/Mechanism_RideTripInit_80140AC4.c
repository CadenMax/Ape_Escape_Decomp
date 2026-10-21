#include "ctx.h"
#include "specterride.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 x;                              // path node x
    s16 y;                              // path node y
    s16 z;                              // path node z
    s16 rx;                             // path node x angle (degrees * 100)
    s16 ry;                             // path node y angle (degrees * 100)
    s16 rz;                             // path node z angle (degrees * 100)
    s16 unkC;
    s16 next;                           // path node: index of the next node
} Node;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern RideSndLoop D_801434C0_rideLoopSE_50AD;
extern RideSndLoop D_801434C4_rideLoopSE_50AE;

extern void RotMatrixZYX(SVECTOR *, void *);
extern s16 Sound_PlayLoopedAddSlot_80088590(s32, s32);

s32 Mechanism_RideTripInit_80140AC4(Mechanism *self) {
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
                obj->unk22 = node->next;
                i++;
            } while (i < self->unkA);
        }

        D_800B4E24_roomModels[obj->model].posX = node->x;
        D_800B4E24_roomModels[obj->model].posY = node->y;
        D_800B4E24_roomModels[obj->model].posZ = node->z;
        obj->x = node->x;
        obj->y = node->y;
        obj->z = node->z;
        rot.vx = -(node->rx << 12) / 36000;
        rot.vy = -(node->ry << 12) / 36000;
        rot.vz = -(node->rz << 12) / 36000;
        RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
    } else {
        self->state = 2;
        obj->unk22 = self->unkC;
        D_800EC410_game.playerMode = 2;

        if (D_801434C0_rideLoopSE_50AD.handle < 0) {
            D_801434C0_rideLoopSE_50AD.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AD);
            D_801434C0_rideLoopSE_50AD.active = 1;
        }

        if (D_801434C4_rideLoopSE_50AE.handle < 0) {
            D_801434C4_rideLoopSE_50AE.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AE);
            D_801434C4_rideLoopSE_50AE.active = 1;
        }
    }

    return 0;
}
