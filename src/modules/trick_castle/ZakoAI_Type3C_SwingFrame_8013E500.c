#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct AnimData {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} AnimData;

extern Player D_800EC2A0_player;
extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type3C_SwordHitSpheres_8013E384(Zako *, s32, s32);
extern s32 ZakoAI_Type3C_SwordHitResult_8013E334(Zako *);

s32 ZakoAI_Type3C_SwingFrame_8013E500(Zako *z, s32 turnUntil, s32 seFrame, s32 hitEnd, s32 se) {
    s32 seAt;
    s32 base;
    s32 frame;

    if (((s32) z->animFrame < (s32) (((AnimData *)z->animTable)[z->anim].start + turnUntil)) || (turnUntil == 0)) {
        Obj_TurnToward_8005687C(z, (s16) (D_800EC2A0_player.posX - z->posX),
                      (s16) (D_800EC2A0_player.posZ - z->posZ), 0, (s32) z->turnSpeed);
    }

    base = ((AnimData *)z->animTable)[z->anim].start;
    frame = z->animFrame;
    seAt = base + seFrame;
    if (frame == seAt) {
        Obj_PlaySE_80055424(z, se);
        return 0;
    }

    if (seAt < frame) {
        if (frame < (base + hitEnd)) {
            ZakoAI_Type3C_SwordHitSpheres_8013E384(z, z->attach1, z->attach0);
        }

        if ((s32) z->animFrame == (s32) (((AnimData *)z->animTable)[z->anim].start + hitEnd)) {
            if (ZakoAI_Type3C_SwordHitResult_8013E334(z) != 0) {
                z->flags.w |= 1;
            }
        }

        return 1;
    }

    return 0;
}
