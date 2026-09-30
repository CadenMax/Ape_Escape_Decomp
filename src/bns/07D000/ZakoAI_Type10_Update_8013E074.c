#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern Player D_800EC2A0_player;

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void func_80058154(Zako *, s16);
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
extern void ZakoAI_Type10_DiveStartFX_8013DB7C(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type10_Dive_8013DE8C(Zako *);
extern void ZakoAI_Type10_DiveTrailFX_8013DBB8(Zako *);
extern void ZakoAI_Type10_Return_8013DDC8(Zako *);

// ZAKO type 0x10/0x4B (level 21, rooms 0x3B-0x3E): same code as 078000's ZakoAI_Type10_Update_8013E150.
void ZakoAI_Type10_Update_8013E074(Zako *arg0) {
    s16 temp;

    if (arg0->flags.bits.init == 0) {
        arg0->turnSpeed = 0x5B;
        temp = arg0->homeY - 0xC8;
        arg0->homeY = temp;
        arg0->posY = temp;
        arg0->shadowSize = 0x64;
        arg0->flags.bits.hittable = 0;
        arg0->flags.bits.b24 = 2;
        arg0->radius = 0x3C;
        arg0->attack = 0x201;
        arg0->collFlags = -0x7EFD;
        arg0->viewRadius = 0x64;
        arg0->anim = 0;
        arg0->hitAnim = 1;
        arg0->drops = 1;
        arg0->animFrame = ((Entry *)arg0->animTable)->unk0;
        arg0->flags.bits.hasAttach = 1;
        arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 0xA, 0x9C);
        arg0->attach1 = Zako_AllocAttachPoint_80057160(arg0, 6, 0x70);
        Zako_InitOrbit_80055F3C(arg0, 8);
        arg0->flags.bits.init = 1;
    }
    func_80058154(arg0, arg0->radius);
    if (ZakoAI_Type10_CheckHit_8013DFF0(arg0) != 0) {
        return;
    }
    switch (arg0->state) {
    case 1:
        Zako_OrbitHome_80055E8C(arg0, 8);
        Zako_ReturnToHomeY_80055BBC(arg0, 8);
        ZakoAI_Type10_KeepAboveGround_8013DDA8(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            if (Zako_SeesPlayer_800567D8(arg0, 0x168, -0x1000, 0x400) != 0) {
                ZakoAI_Type10_StartWindup_8013DD5C(arg0);
            }
        }
        break;
    case 2:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2);
        Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->posX, D_800EC2A0_player.posZ - arg0->posZ, 0, 0x1000);
        ZakoAI_Type10_DrawGlow_8013DC84(arg0);
        ZakoAI_Type10_Sparks_8013DC04(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 3;
            arg0->unkA8 = 0;
            arg0->flags.bits.b16 = 1;
            arg0->unkBC = D_800EC2A0_player.posX;
            arg0->unkC0 = D_800EC2A0_player.posZ;
            arg0->unkBE = D_800EC2A0_player.posY - 0xC8;
            arg0->unk8F = 0;
            ZakoAI_Type10_DiveStartFX_8013DB7C(arg0);
        }
        break;
    case 3:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2);
        if (arg0->unk8F < 3) {
            arg0->unk8F++;
            if (arg0->unk8F == 3) {
                Obj_PlaySE_80055424(arg0, 0xA6);
            }
        }
        ZakoAI_Type10_Dive_8013DE8C(arg0);
        ZakoAI_Type10_DrawGlow_8013DC84(arg0);
        ZakoAI_Type10_Sparks_8013DC04(arg0);
        ZakoAI_Type10_DiveTrailFX_8013DBB8(arg0);
        break;
    case 4:
        ZakoAI_Type10_Return_8013DDC8(arg0);
        break;
    }
}
