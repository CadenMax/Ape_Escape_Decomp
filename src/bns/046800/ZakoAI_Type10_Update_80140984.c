#include "ctx.h"
#include "zako.h"
#include "player.h"

typedef struct AnimEntry {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
} AnimEntry;

extern Player D_800EC2A0_player;

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void func_80058154(Zako *, s16);
extern s32 ZakoAI_Type10_CheckSpikeHit_80140900(Zako *);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void ZakoAI_Type10_KeepAboveGround_801406F8(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void ZakoAI_Type10_StartAttack_801406A8(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type10_Dive_801407DC(Zako *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void ZakoAI_Type10_StartReturn_8014061C(Zako *);
extern void ZakoAI_Type10_ReturnToOrbit_80140718(Zako *);
extern void Zako_PlayCycleSE_80054240(Zako *);

void ZakoAI_Type10_Update_80140984(Zako *arg0) {
    s32 temp;
    u8 idx;

    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->shadowSize = 0x32;
        arg0->turnSpeed = 0x5B;
        arg0->radius = 0x3C;
        arg0->attack = 0x201;
        arg0->collFlags = -0x7EFD;
        arg0->viewRadius = 0x64;
        arg0->hitAnim = 1;
        arg0->drops = 1;
        temp = (u16)arg0->homeY - 0xC8;
        arg0->homeY = temp;
        arg0->posY = (s16) temp;
        arg0->anim = 0;
        arg0->flags.w &= ~0x1000;
        arg0->animFrame = ((AnimEntry *)arg0->animTable)->unk0;
        Zako_InitOrbit_80055F3C(arg0, 8);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (ZakoAI_Type10_CheckSpikeHit_80140900(arg0) != 0) {
        return;
    }
    switch (arg0->state) {
    case 1:
        Zako_OrbitHome_80055E8C(arg0, 8);
        Zako_ReturnToHomeY_80055BBC(arg0, 8);
        ZakoAI_Type10_KeepAboveGround_801406F8(arg0);
        if ((Obj_Countdown_800558AC(arg0, -1) == 0) && (Zako_SeesPlayer_800567D8(arg0, 0x168, -0x1000, 0x400) != 0)) {
            ZakoAI_Type10_StartAttack_801406A8(arg0);
        }
        break;
    case 2:
        Obj_TurnToward_8005687C(arg0, (s16) (D_800EC2A0_player.posX - arg0->posX), (s16) (D_800EC2A0_player.posZ - arg0->posZ), 0, 0x1000);
        if ((s32) arg0->animFrame >= (s32) (((AnimEntry *)arg0->animTable)[arg0->anim].unk2 - 0xA)) {
            arg0->state = 3;
            arg0->unkA8 = 0;
            arg0->flags.w |= 0x10000;
            arg0->unkBC = D_800EC2A0_player.posX;
            arg0->unkC0 = D_800EC2A0_player.posZ;
            arg0->unkBE = D_800EC2A0_player.posY - 0xC8;
            arg0->unk8F = 0;
        }
        break;
    case 3:
        if (arg0->unk8F < 3) {
            arg0->unk8F = arg0->unk8F + 1;
            if (arg0->unk8F == 3) {
                Obj_PlaySE_80055424(arg0, 0xA6);
            }
        }
        ZakoAI_Type10_Dive_801407DC(arg0);
        if (Zako_GetGroundY_80056C78(arg0, 0, 0, 0) < arg0->posY) {
            ZakoAI_Type10_StartReturn_8014061C(arg0);
        } else {
            idx = arg0->anim;
            if (((u32) arg0->animFrame >= (u32) ((AnimEntry *)arg0->animTable)[idx].unk2) && (idx == 2)) {
                arg0->anim = 4;
                arg0->animFrame = ((AnimEntry *)arg0->animTable)[4].unk0;
            }
        }
        break;
    case 4:
        ZakoAI_Type10_ReturnToOrbit_80140718(arg0);
        break;
    }
    Zako_PlayCycleSE_80054240(arg0);
}
