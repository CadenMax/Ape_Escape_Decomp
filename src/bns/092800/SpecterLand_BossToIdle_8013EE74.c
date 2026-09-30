#include "ctx.h"

typedef struct {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
} Unk80141880;

extern Unk80141880 D_80141880_bossCtl;
extern u8 D_80142260_bossBody[];

extern void SpecterLand_BossSetState_8013EF00(s32 arg0);
extern void SpecterLand_BossSetAnim_8013EF0C(u8 *arg0, s32 arg1);

void SpecterLand_BossToIdle_8013EE74(void) {
    SpecterLand_BossSetState_8013EF00(1);
    SpecterLand_BossSetAnim_8013EF0C(D_80142260_bossBody, 0);
    D_80141880_bossCtl.unk14 = 0x1E;
    D_80141880_bossCtl.unk10 = 0;
}
