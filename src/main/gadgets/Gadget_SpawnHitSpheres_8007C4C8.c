#include "ctx.h"
#include "player.h"
#include "gadget.h"

typedef struct Unk8005815CSub {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    SVECTOR unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Unk8005815CSub;

extern Player D_800EC2A0_player;
extern Gadgets D_800F51E0_gadgets;

extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

void Gadget_SpawnHitSpheres_8007C4C8(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    Unk8005815CSub *shape;

    shape = Collision_AllocShape_80072280();
    if (shape != 0) {
        shape->unk0 = (D_800F51E0_gadgets.u.stunClub.base.vx + D_800F51E0_gadgets.u.stunClub.tip.vx * 7) >> 3;
        shape->unk4 = (D_800F51E0_gadgets.u.stunClub.base.vy + D_800F51E0_gadgets.u.stunClub.tip.vy * 7) >> 3;
        shape->unk8 = (D_800F51E0_gadgets.u.stunClub.base.vz + D_800F51E0_gadgets.u.stunClub.tip.vz * 7) >> 3;
        shape->unk20 = arg1 + 0x20;
        shape->unk18 = D_800EC2A0_player.dir;
        shape->unk24 = arg2;
        shape->unk26 = arg3;
        D_800F51E0_gadgets.u.stunClub.hitA = shape;
        Collision_Set_80071EA4(6, shape, &D_800EC2A0_player);
    }
    shape = Collision_AllocShape_80072280();
    if (shape != 0) {
        shape->unk0 = (D_800F51E0_gadgets.u.stunClub.base.vx * 5 + D_800F51E0_gadgets.u.stunClub.tip.vx * 3) >> 3;
        shape->unk4 = (D_800F51E0_gadgets.u.stunClub.base.vy * 5 + D_800F51E0_gadgets.u.stunClub.tip.vy * 3) >> 3;
        shape->unk8 = (D_800F51E0_gadgets.u.stunClub.base.vz * 5 + D_800F51E0_gadgets.u.stunClub.tip.vz * 3) >> 3;
        shape->unk20 = arg1;
        shape->unk18 = D_800EC2A0_player.dir;
        shape->unk24 = arg2;
        shape->unk26 = arg3;
        D_800F51E0_gadgets.u.stunClub.hitB = shape;
        Collision_Set_80071EA4(6, shape, &D_800EC2A0_player);
    }
}
