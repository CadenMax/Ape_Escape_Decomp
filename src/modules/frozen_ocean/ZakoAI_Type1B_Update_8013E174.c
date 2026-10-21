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

// The type-7 walker's rider, spawned by ZakoAI_Type07_Init with the host's slot in parent; killed when the host's status is 1 (Type07 sets it once its back target is off).
void ZakoAI_Type1B_Update_8013E174(Zako *z, s32 arg1, s32 arg2) {
    Zako *host;
    s32 state;

    host = &D_800E6A20_zako[z->parent];

    if (!((z->flags.w >> 3) & 1)) {
        z->shadowSize = 0;
        z->turnSpeed = 0x1000;
        z->flags.w |= 0x2000;
        z->attach0 = Zako_AllocAttachPoint_80057160(z, 6, 0x47);
        z->state = 1;
        z->anim = 0;
        z->animFrame = z->animTable[0];
        z->flags.w |= 8;
    }

    if ((u16)host->status == 1) {
        Zako_Kill_80051EB8(z, 0);
        return;
    }

    ZakoAI_Type1B_RideHost_8013DED0(z);
    state = z->state;
    switch (state) {
    case 1:
        Obj_TurnToward_8005687C(z, host->dir.vx, host->dir.vz, 0, z->turnSpeed);
        ZakoAI_Type1B_DrawLight_8013DEFC(z, 0);

        if (host->state == 4) {
            z->state = 2;
            z->anim = 1;
            z->animFrame = z->animTable[2];
            Zako_TurnToPlayer_8005698C(z);
            Obj_PlaySE_80055424(z, 0x54);
        }
        break;
    case 2:
        ZakoAI_Type1B_DrawLight_8013DEFC(z, 1);

        if (host->state != 4) {
            z->state = 3;
            z->anim = state;
            z->animFrame = z->animTable[4];
            Obj_Countdown_800558AC(z, 0x1E);
        }
        break;
    case 3:
        Zako_TurnToPlayer_8005698C(z);
        ZakoAI_Type1B_Shoot_8013DF80(z);
        ZakoAI_Type1B_DrawLight_8013DEFC(z, 1);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 1;
            z->anim = 0;
            z->animFrame = z->animTable[0];
        }
        break;
    }
}
