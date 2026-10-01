#include "ctx.h"
#include "player.h"

typedef struct Obj {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Obj;

typedef struct Emitter {
    Obj *unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Emitter;

extern Player D_800EC2A0_player;
extern Obj *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32 arg0, Obj *arg1, s32 arg2);

void FinalGet_AddHitSphere_8013D1FC(Emitter *em, s32 arg1, s32 radius, s16 arg3, s16 arg4) {
    s32 dx;
    s32 dz;
    Obj *obj;

    dx = D_800EC2A0_player.posX - em->unk4;
    dz = D_800EC2A0_player.posZ - em->unk8;
    if (((dx * dx) + (dz * dz)) > 0x24000) {
        em->unk0 = 0;
        return;
    }
    obj = Collision_AllocShape_80072280();
    em->unk0 = obj;
    if (obj != 0) {
        obj->unk0 = em->unk4;
        em->unk0->unk4 = em->unk6;
        em->unk0->unk8 = em->unk8;
        em->unk0->unk20 = radius;
        em->unk0->unk24 = arg3 | 1;
        em->unk0->unk26 = arg4;
        Collision_Set_80071EA4(7, em->unk0, arg1);
    }
}
