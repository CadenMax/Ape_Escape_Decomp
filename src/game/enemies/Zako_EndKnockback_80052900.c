#include "ctx.h"
#include "zako.h"

typedef struct Struct80052900Entry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Struct80052900Entry;

extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_Defeat_80051F3C(Zako *);
extern s8 D_800E78A8_zakoLife;

void Zako_EndKnockback_80052900(Zako *z) {
    u8 anim;

    z->kbMode = 0;
    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;

    if (z->life == 0) {
        if ((z->flags.w >> 21) & 1) {
            Zako_EnableCollision_80051DEC(z);
        } else {
            Obj_PlaySE_80055424(z, 0x15);

            if (D_800E78A8_zakoLife != 0) {
                Zako_Defeat_80051F3C(z);
            }
        }
    } else {
        anim = z->prevAnim;
        if (anim != z->anim) {
            z->anim = anim;
            z->animFrame = ((Struct80052900Entry *)z->animTable)[z->anim].start;
        }
    }
}
