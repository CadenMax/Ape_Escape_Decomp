#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "roommodel.h"

typedef struct Eff {
    s32 x, y, z;
    u8 padC[0xC];
    SVECTOR rot;
    s16 radius;                         // CollisionShape.radius
    u8 pad22[2];
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} Eff;

extern RoomModel *D_800B4E24_roomModels;

extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);

s32 Mechanism_SwingPairApply_8013D1C4(Mechanism *self) {
    SVECTOR rot;
    Eff *e;
    s32 type;
    s32 x;

    type = *D_800B4E24_roomModels[self->unkA].model & 0xF;
    if (type != 3) {
        return 0;
    }

    rot.vz = 0;
    rot.vx = 0;
    rot.vy = self->unk6;
    RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[self->unkA].rotOrMtx);

    if ((*D_800B4E24_roomModels[self->unkC].model & 0xF) != type) {
        return 0;
    }

    rot.vz = 0;
    rot.vx = 0;
    // "* -1" keeps the sign-extending lh; a plain negation narrows to lhu
    rot.vy = self->unk6 * -1;
    RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[self->unkC].rotOrMtx);

    if (self->state == 6) {
        return 0;
    }

    rot.vy = 0;
    rot.vx = 0;
    rot.vz = -0x1000;
    e = Collision_AllocShape_80072280();
    if (e == 0) {
        return 0;
    }

    e->rot = rot;
    x = D_800B4E24_roomModels[self->unkA].posX;
    e->x = x + (D_800B4E24_roomModels[self->unkC].posX - x) / 2;
    e->y = D_800B4E24_roomModels[self->unkA].posY;
    e->z = D_800B4E24_roomModels[self->unkA].posZ;
    e->radius = 0x100;
    e->unk24 = 1;
    e->flags = 0x203;
    Collision_Set_80071EA4(6, e, 0);
    return 0;
}
