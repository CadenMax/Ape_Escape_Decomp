#include "ctx.h"

typedef struct {
    s8 unk0;
    s8 pad[0x13];
    s32 unk14;
    s32 unk18;
} Unk80141880;

extern Unk80141880 D_80141880_bossCtl;

extern void SpecterLand_BossToIdle_8013EE74(void);
extern void SpecterLand_BossLoopSEStart_8013DF38(s32);
extern void Sound_PlaySE_800878D0(s32);

void SpecterLand_BossStartFight_8013EEB8(void) {
    D_80141880_bossCtl.unk0 = 0;
    SpecterLand_BossToIdle_8013EE74();
    D_80141880_bossCtl.unk18 = 0;
    D_80141880_bossCtl.unk14 = 0x5A;
    SpecterLand_BossLoopSEStart_8013DF38(0xB1);
    Sound_PlaySE_800878D0(4);
}
