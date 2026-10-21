#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    u16 start;                          // first frame
    u16 end;                            // last frame
} Unk88;

extern void Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type6A_SwingHitSpheres_8013EC88(Zako *z) {
    SVECTOR midA;
    SVECTOR midB;
    SVECTOR *a;
    SVECTOR *b;
    u8 anim;

    anim = z->anim;
    if (anim == 9) {
        z->animFrame = z->animFrame + 1;
        return;
    }

    if (anim == 7) {
        return;
    }

    a = ((SVECTOR *)z->attach0);
    b = ((SVECTOR *)z->attach1);
    midA.vx = (z->posX + a->vx) / 2;
    midA.vy = a->vy;
    midA.vz = (z->posZ + a->vz) / 2;
    midB.vx = (z->posX + b->vx) / 2;
    midB.vy = b->vy;
    midB.vz = (z->posZ + b->vz) / 2;

    Zako_AddHitSphereNear_80058240(z, 0xC8, a->vx, a->vy, a->vz, 1, 0x203);
    Zako_AddHitSphereNear_80058240(z, 0xC8, b->vx, b->vy, b->vz, 1, 0x203);
    Zako_AddHitSphereNear_80058240(z, 0xC8, midA.vx, midA.vy, midA.vz, 1, 0x203);
    Zako_AddHitSphereNear_80058240(z, 0xC8, midB.vx, midB.vy, midB.vz, 1, 0x203);

    if (z->animFrame == ((((Unk88 *)z->animTable)[z->anim].start + ((Unk88 *)z->animTable)[z->anim].end) >> 1)) {
        Obj_PlaySE_80055424(z, 0x14);
    }
}
