#include "ctx.h"
#include "zako.h"
#include "player.h"

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Entry;

extern Player D_800EC2A0_player;

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 ZakoAI_Type10_CheckSpikeHit_801416DC(Zako *);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void ZakoAI_Type10_KeepAboveGround_801414D4(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void ZakoAI_Type10_StartAttack_80141484(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type10_Charge_801415B8(Zako *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void ZakoAI_Type10_StartReturn_801413F8(Zako *);
extern void ZakoAI_Type10_ReturnToOrbit_801414F4(Zako *);
extern void Zako_PlayCycleSE_80054240(Zako *);

void ZakoAI_Type10_Update_80141760(Zako *z) {
    s16 y;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->radius = 0x3C;
        z->attack = 0x201;
        z->collFlags = -0x7EFD;
        z->height = 0x64;
        z->hitAnim = 1;
        z->drops = 1;
        y = z->homeY - 0xC8;
        z->homeY = y;
        z->posY = y;
        z->anim = 0;
        z->flags.w &= ~0x1000;
        z->animFrame = ((Entry *)z->animTable)->start;
        Zako_InitOrbit_80055F3C(z, 8);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (ZakoAI_Type10_CheckSpikeHit_801416DC(z) != 0) {
        return;
    }

    switch (z->state) {
    case 1:
        Zako_OrbitHome_80055E8C(z, 8);
        Zako_ReturnToHomeY_80055BBC(z, 8);
        ZakoAI_Type10_KeepAboveGround_801414D4(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            if (Zako_SeesPlayer_800567D8(z, 0x168, -0x1000, 0x400) != 0) {
                ZakoAI_Type10_StartAttack_80141484(z);
            }
        }
        break;
    case 2:
        Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0x1000);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end - 0xA) {
            z->state = 3;
            z->unkA8 = 0;
            z->flags.w |= 0x10000;
            z->unkBC = D_800EC2A0_player.posX;
            z->unkC0 = D_800EC2A0_player.posZ;
            z->unkBE = D_800EC2A0_player.posY - 0xC8;
            z->unk8F = 0;
        }
        break;
    case 3:
        if (z->unk8F < 3) {
            z->unk8F++;
            if (z->unk8F == 3) {
                Obj_PlaySE_80055424(z, 0xA6);
            }
        }

        ZakoAI_Type10_Charge_801415B8(z);

        if (Zako_GetGroundY_80056C78(z, 0, 0, 0) < z->posY) {
            ZakoAI_Type10_StartReturn_801413F8(z);
        } else if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (z->anim == 2) {
                z->anim = 4;
                z->animFrame = ((Entry *)z->animTable)[4].start;
            }
        }
        break;
    case 4:
        ZakoAI_Type10_ReturnToOrbit_801414F4(z);
        break;
    }

    Zako_PlayCycleSE_80054240(z);
}
