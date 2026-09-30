#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void ZakoAI_Type1B_RideHost_8013DED0(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type1B_DrawLight_8013DEFC(Zako *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type1B_Shoot_8013DF80(Zako *);

// // The type-7 walker's rider, spawned by ZakoAI_Type07_Init with the host's slot in unkCA; removed when the host's back target is gone (host unk5E == 1).
void ZakoAI_Type1B_Update_8013E174(Zako *arg0, s32 arg1, s32 arg2) {
    Zako *temp_s2;
    s32 temp_s1;

    temp_s2 = &D_800E6A20_zako[arg0->parent];
    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->shadowSize = 0;
        arg0->turnSpeed = 0x1000;
        arg0->flags.w |= 0x2000;
        arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 6, 0x47);
        arg0->state = 1;
        arg0->anim = 0;
        arg0->animFrame = arg0->animTable[0];
        arg0->flags.w |= 8;
    }
    if ((u16)temp_s2->status == 1) {
        Zako_Kill_80051EB8(arg0, 0);
        return;
    }
    ZakoAI_Type1B_RideHost_8013DED0(arg0);
    temp_s1 = arg0->state;
    switch (temp_s1) {
    case 1:
        Obj_TurnToward_8005687C(arg0, temp_s2->dir.vx, temp_s2->dir.vz, 0, arg0->turnSpeed);
        ZakoAI_Type1B_DrawLight_8013DEFC(arg0, 0);
        if (temp_s2->state == 4) {
            arg0->state = 2;
            arg0->anim = 1;
            arg0->animFrame = arg0->animTable[2];
            Zako_TurnToPlayer_8005698C(arg0);
            Obj_PlaySE_80055424(arg0, 0x54);
        }
        break;
    case 2:
        ZakoAI_Type1B_DrawLight_8013DEFC(arg0, 1);
        if (temp_s2->state != 4) {
            arg0->state = 3;
            arg0->anim = temp_s1;
            arg0->animFrame = arg0->animTable[4];
            Obj_Countdown_800558AC(arg0, 0x1E);
        }
        break;
    case 3:
        Zako_TurnToPlayer_8005698C(arg0);
        ZakoAI_Type1B_Shoot_8013DF80(arg0);
        ZakoAI_Type1B_DrawLight_8013DEFC(arg0, 1);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 1;
            arg0->anim = 0;
            arg0->animFrame = arg0->animTable[0];
        }
        break;
    }
}
