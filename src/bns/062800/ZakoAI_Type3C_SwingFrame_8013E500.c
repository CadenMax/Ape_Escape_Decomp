#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct AnimData {
    u16 unk0;
    u16 unk2;
} AnimData;

extern Player D_800EC2A0_player;
extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type3C_SwordHitSpheres_8013E384(Zako *, s32, s32);
extern s32 ZakoAI_Type3C_SwordHitResult_8013E334(Zako *);

s32 ZakoAI_Type3C_SwingFrame_8013E500(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_v0;
    s32 temp_a0;
    s32 temp_v1;

    if (((s32) arg0->animFrame < (s32) (((AnimData *)arg0->animTable)[arg0->anim].unk0 + arg1)) || (arg1 == 0)) {
        Obj_TurnToward_8005687C(arg0, (s16) (D_800EC2A0_player.posX - arg0->posX),
                      (s16) (D_800EC2A0_player.posZ - arg0->posZ), 0, (s32) arg0->turnSpeed);
    }
    temp_a0 = ((AnimData *)arg0->animTable)[arg0->anim].unk0;
    temp_v1 = arg0->animFrame;
    temp_v0 = temp_a0 + arg2;
    if (temp_v1 == temp_v0) {
        Obj_PlaySE_80055424(arg0, arg4);
        return 0;
    }
    if (temp_v0 < temp_v1) {
        if (temp_v1 < (temp_a0 + arg3)) {
            ZakoAI_Type3C_SwordHitSpheres_8013E384(arg0, arg0->attach1, arg0->attach0);
        }
        if ((s32) arg0->animFrame == (s32) (((AnimData *)arg0->animTable)[arg0->anim].unk0 + arg3)) {
            if (ZakoAI_Type3C_SwordHitResult_8013E334(arg0) != 0) {
                arg0->flags.w |= 1;
            }
        }
        return 1;
    }
    return 0;
}
