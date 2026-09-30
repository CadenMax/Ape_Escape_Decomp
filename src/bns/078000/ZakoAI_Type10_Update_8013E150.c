#include "ctx.h"
#include "zako.h"
#include "player.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;


extern Player D_800EC2A0_player;

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void func_80058154(Zako *, s16);
extern s32 ZakoAI_Type10_CheckHit_8013E0CC(Zako *);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void ZakoAI_Type10_KeepAboveGround_8013DE84(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void ZakoAI_Type10_StartWindup_8013DE38(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void ZakoAI_Type10_DrawGlow_8013DD60(Zako *);
extern void ZakoAI_Type10_Sparks_8013DCE0(Zako *);
extern void ZakoAI_Type10_DiveStartFX_8013DC58(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type10_Dive_8013DF68(Zako *);
extern void ZakoAI_Type10_DiveTrailFX_8013DC94(Zako *);
extern void ZakoAI_Type10_Return_8013DEA4(Zako *);

// ZAKO type 0x10/0x4B (level 21, rooms 0x38-0x3A): orbits home, locks Spike's position and dives at it (same AI as 03E000's type 0x10, plus spark/glow effects).
void ZakoAI_Type10_Update_8013E150(Zako *arg0) {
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
        arg0->animFrame = arg0->animTable[0];
        arg0->flags.bits.hasAttach = 1;
        arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 0xA, 0x9C);
        arg0->attach1 = Zako_AllocAttachPoint_80057160(arg0, 6, 0x70);
        Zako_InitOrbit_80055F3C(arg0, 8);
        arg0->flags.bits.init = 1;
    }
    func_80058154(arg0, arg0->radius);
    if (ZakoAI_Type10_CheckHit_8013E0CC(arg0) != 0) {
        return;
    }
    switch (arg0->state) {
    case 1:
        Zako_OrbitHome_80055E8C(arg0, 8);
        Zako_ReturnToHomeY_80055BBC(arg0, 8);
        ZakoAI_Type10_KeepAboveGround_8013DE84(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            if (Zako_SeesPlayer_800567D8(arg0, 0x168, -0x1000, 0x400) != 0) {
                ZakoAI_Type10_StartWindup_8013DE38(arg0);
            }
        }
        break;
    case 2:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2);
        Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->posX, D_800EC2A0_player.posZ - arg0->posZ, 0, 0x1000);
        ZakoAI_Type10_DrawGlow_8013DD60(arg0);
        ZakoAI_Type10_Sparks_8013DCE0(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 3;
            arg0->unkA8 = 0;
            arg0->flags.bits.b16 = 1;
            arg0->unkBC = D_800EC2A0_player.posX;
            arg0->unkC0 = D_800EC2A0_player.posZ;
            arg0->unkBE = D_800EC2A0_player.posY - 0xC8;
            arg0->unk8F = 0;
            ZakoAI_Type10_DiveStartFX_8013DC58(arg0);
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
        ZakoAI_Type10_Dive_8013DF68(arg0);
        ZakoAI_Type10_DrawGlow_8013DD60(arg0);
        ZakoAI_Type10_Sparks_8013DCE0(arg0);
        ZakoAI_Type10_DiveTrailFX_8013DC94(arg0);
        break;
    case 4:
        ZakoAI_Type10_Return_8013DEA4(arg0);
        break;
    }
}
