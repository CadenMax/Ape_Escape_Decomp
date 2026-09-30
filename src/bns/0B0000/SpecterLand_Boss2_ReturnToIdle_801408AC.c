#include "ctx.h"

typedef struct Actor {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x32 - 0x6];
    u8 unk32;
    u8 unk33;
    u8 pad34[4];
    s32 unk38;
    u8 pad3C[4];
    s32 unk40;
} Actor;

typedef struct Unk80144BE8 {
    u8 pad0[0xC];
    u8 unkC;
    u8 padD[3];
    s16 unk10;
} Unk80144BE8;

extern Unk80144BE8 D_80144BE8_bossCtl;
extern u16 D_800AE9D0_rand1;

extern void SpecterLand_Boss2_SetAnim_801406F8(Actor *);

void SpecterLand_Boss2_ReturnToIdle_801408AC(s32 arg0, s32 arg1) {
    u16 temp;

    D_80144BE8_bossCtl.unkC = 0;
    SpecterLand_Boss2_SetAnim_801406F8((Actor *)0);
    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_80144BE8_bossCtl.unk10 = arg0 + (((s32) ((u32) temp >> 8) * arg1) >> 8);
    D_800AE9D0_rand1 = temp;
}
