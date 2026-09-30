#include "ctx.h"
#include "zako.h"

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

extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

Unk8005815CSub *Zako_AddHitSphere_8005815C(Zako *z, s16 radius, s16 px, s16 py, s16 pz, s16 attack, s16 collFlags) {
    Unk8005815CSub *shape;

    shape = Collision_AllocShape_80072280();
    if (shape != 0) {
        shape->unk18 = z->dir;
        shape->unk0 = px;
        shape->unk4 = py;
        shape->unk8 = pz;
        shape->unk20 = radius;
        shape->unk22 = 0;
        shape->unk24 = attack;
        shape->unk26 = collFlags;
        Collision_Set_80071EA4(6, shape, z);
    }
    return shape;
}
