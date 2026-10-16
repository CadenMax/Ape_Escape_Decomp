#include "ctx.h"
#include "room56boss.h"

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

extern Room56BossCtl D_80144BE8_bossCtl;
extern u16 D_800AE9D0_rand1;

extern void SpecterLand_Room56Boss_SetAnim_801406F8(Actor *);

void SpecterLand_Room56Boss_ReturnToIdle_801408AC(s32 base, s32 range) {
    u16 r;

    D_80144BE8_bossCtl.state = 0;
    SpecterLand_Room56Boss_SetAnim_801406F8((Actor *)0); // SetAnim takes an s32 anim: this is anim 0
    r = (D_800AE9D0_rand1 * 5) + 1;
    D_80144BE8_bossCtl.timer = base + (((s32) ((u32) r >> 8) * range) >> 8);
    D_800AE9D0_rand1 = r;
}
