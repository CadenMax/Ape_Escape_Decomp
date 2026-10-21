#include "ctx.h"
#include "zako.h"
#include "player.h"

typedef struct Entry {
    u16 start;                          // first frame
    u16 end;                            // last frame
} Entry;


extern Player D_800EC2A0_player;

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 ZakoAI_Type10_CheckSpikeHit_80140548(Zako *);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void ZakoAI_Type10_KeepAboveGround_80140300(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void ZakoAI_Type10_StartAttack_801402B4(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void ZakoAI_Type10_AttachEffect_801401DC(Zako *);
extern void ZakoAI_Type10_Sparks_8014015C(Zako *);
extern void ZakoAI_Type10_ChargeBurst_801400D4(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type10_Charge_801403E4(Zako *);
extern void ZakoAI_Type10_ChargeTrail_80140110(Zako *);
extern void ZakoAI_Type10_ReturnToOrbit_80140320(Zako *);

void ZakoAI_Type10_Update_801405CC(Zako *z) {
    s16 homeY;

    if (z->flags.bits.init == 0) {
        z->turnSpeed = 0x5B;
        homeY = z->homeY - 0xC8;
        z->homeY = homeY;
        z->posY = homeY;
        z->shadowSize = 0x64;
        z->flags.bits.hittable = 0;
        z->flags.bits.b24 = 2;
        z->radius = 0x3C;
        z->attack = 0x201;
        z->collFlags = -0x7EFD;
        z->height = 0x64;
        z->anim = 0;
        z->hitAnim = 1;
        z->drops = 1;
        z->animFrame = z->animTable[0];
        z->flags.bits.hasAttach = 1;
        z->attach0 = Zako_AllocAttachPoint_80057160(z, 0xA, 0x9C);
        z->attach1 = Zako_AllocAttachPoint_80057160(z, 6, 0x70);
        Zako_InitOrbit_80055F3C(z, 8);
        z->flags.bits.init = 1;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (ZakoAI_Type10_CheckSpikeHit_80140548(z) != 0) {
        return;
    }

    switch (z->state) {
    case 1:
        Zako_OrbitHome_80055E8C(z, 8);
        Zako_ReturnToHomeY_80055BBC(z, 8);
        ZakoAI_Type10_KeepAboveGround_80140300(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            if (Zako_SeesPlayer_800567D8(z, 0x168, -0x1000, 0x400) != 0) {
                ZakoAI_Type10_StartAttack_801402B4(z);
            }
        }
        break;
    case 2:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);
        Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0x1000);
        ZakoAI_Type10_AttachEffect_801401DC(z);
        ZakoAI_Type10_Sparks_8014015C(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 3;
            z->unkA8 = 0;
            z->flags.bits.b16 = 1;
            z->unkBC = D_800EC2A0_player.posX;
            z->unkC0 = D_800EC2A0_player.posZ;
            z->unkBE = D_800EC2A0_player.posY - 0xC8;
            z->unk8F = 0;
            ZakoAI_Type10_ChargeBurst_801400D4(z);
        }
        break;
    case 3:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);

        if (z->unk8F < 3) {
            z->unk8F++;
            if (z->unk8F == 3) {
                Obj_PlaySE_80055424(z, 0xA6);
            }
        }

        ZakoAI_Type10_Charge_801403E4(z);
        ZakoAI_Type10_AttachEffect_801401DC(z);
        ZakoAI_Type10_Sparks_8014015C(z);
        ZakoAI_Type10_ChargeTrail_80140110(z);
        break;
    case 4:
        ZakoAI_Type10_ReturnToOrbit_80140320(z);
        break;
    }
}
