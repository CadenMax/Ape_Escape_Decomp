#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    u16 unk0;
    u16 unk2;
} Unk88;

extern void Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type6A_SwingHitSpheres_8013EC88(Zako *arg0) {
    SVECTOR sp20;
    SVECTOR sp28;
    SVECTOR *a;
    SVECTOR *b;
    u8 state;

    state = arg0->anim;
    if (state == 9) {
        arg0->animFrame = arg0->animFrame + 1;
        return;
    }
    if (state == 7) {
        return;
    }

    a = ((SVECTOR *)arg0->attach0);
    b = ((SVECTOR *)arg0->attach1);
    sp20.vx = (arg0->posX + a->vx) / 2;
    sp20.vy = a->vy;
    sp20.vz = (arg0->posZ + a->vz) / 2;
    sp28.vx = (arg0->posX + b->vx) / 2;
    sp28.vy = b->vy;
    sp28.vz = (arg0->posZ + b->vz) / 2;

    Zako_AddHitSphereNear_80058240(arg0, 0xC8, a->vx, a->vy, a->vz, 1, 0x203);
    Zako_AddHitSphereNear_80058240(arg0, 0xC8, b->vx, b->vy, b->vz, 1, 0x203);
    Zako_AddHitSphereNear_80058240(arg0, 0xC8, sp20.vx, sp20.vy, sp20.vz, 1, 0x203);
    Zako_AddHitSphereNear_80058240(arg0, 0xC8, sp28.vx, sp28.vy, sp28.vz, 1, 0x203);

    if (arg0->animFrame == ((((Unk88 *)arg0->animTable)[arg0->anim].unk0 + ((Unk88 *)arg0->animTable)[arg0->anim].unk2) >> 1)) {
        Obj_PlaySE_80055424(arg0, 0x14);
    }
}
