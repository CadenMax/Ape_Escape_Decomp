#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Entry;

extern Player D_800EC2A0_player;

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 ZakoAI_Type10_CheckHit_8013DFF0(Zako *);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void ZakoAI_Type10_KeepAboveGround_8013DDA8(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void ZakoAI_Type10_StartWindup_8013DD5C(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void ZakoAI_Type10_DrawGlow_8013DC84(Zako *);
extern void ZakoAI_Type10_Sparks_8013DC04(Zako *);
extern void ZakoAI_Type10_ChargeStartEffect_8013DB7C(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type10_Charge_8013DE8C(Zako *);
extern void ZakoAI_Type10_ChargeTrailEffect_8013DBB8(Zako *);
extern void ZakoAI_Type10_Return_8013DDC8(Zako *);

// ZAKO type 0x10/0x4B (level 21, rooms 0x3B-0x3E): same code as 078000's ZakoAI_Type10_Update_8013E150.
void ZakoAI_Type10_Update_8013E074(Zako *z) {
    s16 y;

    if (z->flags.bits.init == 0) {
        z->turnSpeed = 0x5B;
        y = z->homeY - 0xC8;
        z->homeY = y;
        z->posY = y;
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
        z->animFrame = ((Entry *)z->animTable)->start;
        z->flags.bits.hasAttach = 1;
        z->attach0 = Zako_AllocAttachPoint_80057160(z, 0xA, 0x9C);
        z->attach1 = Zako_AllocAttachPoint_80057160(z, 6, 0x70);
        Zako_InitOrbit_80055F3C(z, 8);
        z->flags.bits.init = 1;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (ZakoAI_Type10_CheckHit_8013DFF0(z) != 0) {
        return;
    }

    switch (z->state) {
    case 1:
        Zako_OrbitHome_80055E8C(z, 8);
        Zako_ReturnToHomeY_80055BBC(z, 8);
        ZakoAI_Type10_KeepAboveGround_8013DDA8(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            if (Zako_SeesPlayer_800567D8(z, 0x168, -0x1000, 0x400) != 0) {
                ZakoAI_Type10_StartWindup_8013DD5C(z);
            }
        }
        break;
    case 2:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);
        Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0x1000);
        ZakoAI_Type10_DrawGlow_8013DC84(z);
        ZakoAI_Type10_Sparks_8013DC04(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 3;
            z->unkA8 = 0;
            z->flags.bits.b16 = 1;
            z->unkBC = D_800EC2A0_player.posX;
            z->unkC0 = D_800EC2A0_player.posZ;
            z->unkBE = D_800EC2A0_player.posY - 0xC8;
            z->unk8F = 0;
            ZakoAI_Type10_ChargeStartEffect_8013DB7C(z);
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

        ZakoAI_Type10_Charge_8013DE8C(z);
        ZakoAI_Type10_DrawGlow_8013DC84(z);
        ZakoAI_Type10_Sparks_8013DC04(z);
        ZakoAI_Type10_ChargeTrailEffect_8013DBB8(z);
        break;
    case 4:
        ZakoAI_Type10_Return_8013DDC8(z);
        break;
    }
}
