#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} AnimEntry;

extern ZakoGen D_800E7860_zakoGen;

extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void ZakoAI_Type3D_LandDust_8013D3BC(s32, s32, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_Kill_80051EB8(Zako *, s32);

void ZakoAI_Type3D_Update_8013DC64(Zako *e) {
    s32 state;
    u32 flags;
    u16 frame;
    u16 base;

    if (!((e->flags.w >> 3) & 1)) {
        e->attack = 1;
        e->collFlags = -0x7DFD;
        e->radius = 0xC8;
        e->shadowSize = 0xC8;
        e->anim = 0;
        e->flags.w &= ~0x1000;
        e->animFrame = ((AnimEntry *)e->animTable)->start;
        e->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(e, e->radius);
    state = e->state;
    switch (state) {
    case 1:
        if (e->animFrame >= ((AnimEntry *)e->animTable)[e->anim].end) {
            e->state = 2;
            e->anim = state;
            e->animFrame = ((AnimEntry *)e->animTable)[1].start;
            Obj_PlaySE_80055424(e, 0x79);
            e->flags.w &= ~1;
            e->hit[0] = Zako_AddHitSphereNear_80058240(e, 0xFA, (s16)e->posX, (s16)e->posY, (s16)e->posZ, 0xA01, 0x203);
            ZakoAI_Type3D_LandDust_8013D3BC((s16)e->posX, (s16)e->posY, (s16)e->posZ);
        }
        break;
    case 2:
        if (Zako_PopHitResult_8005830C(e, 0) == 6) {
            e->flags.w |= 1;
        }

        flags = e->flags.w;
        if (!(flags & 1)) {
            base = ((AnimEntry *)e->animTable)[e->anim].start;
            frame = e->animFrame;
            if (frame == base + 1) {
                e->flags.w = flags | 0x4002;
                Zako_EnableCollision_80051DEC(e);
            } else if (frame == base + 0x2A) {
                Zako_DisableCollision_80051E54(e);
                e->flags.w &= ~0x4000;
                e->flags.w &= ~2;
            }
        }

        if (e->animFrame >= ((AnimEntry *)e->animTable)[e->anim].end) {
            Zako_Kill_80051EB8(e, 0);
            D_800E7860_zakoGen.live--;
        }
        break;
    }
}
