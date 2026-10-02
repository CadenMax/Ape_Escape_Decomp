#include "ctx.h"
#include "specterboss2.h"

extern Boss2Beam D_801452E0_beams[];
extern Boss2Ctl D_80144BE8_bossCtl;
extern void SpecterLand_Boss2_SpawnChargeSparks_8013E098();
extern void Sound_PlaySE_800878D0(s32);

void SpecterLand_Boss2_FireBeam_8013E81C(u8 *self, u8 kind) {
    Boss2Beam *s;
    s32 i;

    s = D_801452E0_beams;
    for (i = 3; i >= 0; i--, s++) {
        if (s->state == 0) {
            s->state = 1;
            s->kind = kind;
            s->timer = 0x40;
            s->from = (SVECTOR *)(self + 0x74);
            s->muzzle = (SVECTOR *)(self + 0x7C);
            SpecterLand_Boss2_SpawnChargeSparks_8013E098();
            if (D_80144BE8_bossCtl.phase != 1 || s->kind != 0) {
                Sound_PlaySE_800878D0(0x92);
            }
            return;
        }
    }
}
