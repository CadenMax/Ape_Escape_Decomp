#include "ctx.h"

typedef struct Unk80144BE8 {
    /* 0x00 */ u8 pad00[0xC];
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 padD[3];
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u8 pad12[5];
    /* 0x17 */ u8 unk17;
    /* 0x18 */ u8 *unk18;
} Unk80144BE8;

extern Unk80144BE8 D_80144BE8_bossCtl;
extern u8 D_80143F18_attackCueRing;

extern void SpecterLand_Boss2_SetAnim_801406F8(s32 arg0);
extern void Effect_SpawnRings_800702E4(void *arg0, void *arg1, s32 arg2, s32 arg3, void *arg4);
extern void Sound_PlaySE_800878D0(s32 arg0);

void SpecterLand_Boss2_ExposeArm_801409AC(void) {
    D_80144BE8_bossCtl.unkC = 0xA;
    D_80144BE8_bossCtl.unk10 = 0x5A;
    SpecterLand_Boss2_SetAnim_801406F8(D_80144BE8_bossCtl.unk17 + 9);
    Effect_SpawnRings_800702E4(D_80144BE8_bossCtl.unk18 + 0x7C, &D_80143F18_attackCueRing, 1, 0, D_80144BE8_bossCtl.unk18 + 0x60);
    Sound_PlaySE_800878D0(0x27);
    Sound_PlaySE_800878D0(0x28);
}
