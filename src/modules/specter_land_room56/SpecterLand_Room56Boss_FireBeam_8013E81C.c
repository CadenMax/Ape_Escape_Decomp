#include "ctx.h"
#include "room56boss.h"

extern Room56BossBeam D_801452E0_beams[];
extern Room56BossCtl D_80144BE8_bossCtl;
extern void SpecterLand_Room56Boss_SpawnChargeSparks_8013E098();
extern void Sound_PlaySE_800878D0(s32);

void SpecterLand_Room56Boss_FireBeam_8013E81C(u8 *self, u8 kind) {
    Room56BossBeam *s;
    s32 i;

    s = D_801452E0_beams;
    for (i = 3; i >= 0; i--, s++) {
        if (s->state == 0) {
            s->state = 1;
            s->kind = kind;
            s->timer = 0x40;
            s->from = (SVECTOR *)(self + 0x74);
            s->muzzle = (SVECTOR *)(self + 0x7C);
            SpecterLand_Room56Boss_SpawnChargeSparks_8013E098();

            if (D_80144BE8_bossCtl.phase != 1 || s->kind != 0) {
                Sound_PlaySE_800878D0(0x92);
            }

            return;
        }
    }
}
