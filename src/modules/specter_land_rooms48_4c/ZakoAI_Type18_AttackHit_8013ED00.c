#include "ctx.h"
#include "zako.h"

typedef struct SubEntry {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} SubEntry;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphere_8005815C(s32, s32, s16, s16, s32, s32, s32);

void ZakoAI_Type18_AttackHit_8013ED00(Zako *z, s32 parent) {
    s32 frame;

    frame = z->animFrame - ((SubEntry *)z->animTable)[z->anim].start;
    if (frame == 0x2A) {
        Obj_PlaySE_80055424(z, 0x1A);
    }

    if (!(z->flags.w & 1) && (frame >= 0x30) && (frame < 0x36)) {
        if (Zako_PopHitResult_8005830C(z, 0) == 6) {
            z->flags.w |= 1;
            return;
        }

        z->hit[0] = Zako_AddHitSphere_8005815C(parent, 0x12C,
            (s16) (z->posX + ((z->dir.vx * 25) >> 9)),
            (s16) (z->posY - 0xC8),
            (s16) (z->posZ + ((z->dir.vz * 25) >> 9)), 1, 0x203);
    }
}
