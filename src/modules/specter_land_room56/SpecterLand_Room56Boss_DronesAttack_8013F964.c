#include "ctx.h"
#include "room56boss.h"

extern u8 D_80144BF7_bossPhase;
extern s32 D_800EC2C4_playerPosX;
extern Room56BossDrone D_80144AA8_drones[];

void SpecterLand_Room56Boss_DronesAttack_8013F964(void) {
    Room56BossDrone *p;
    s32 i;
    u8 mode;

    mode = D_80144BF7_bossPhase;
    if (mode == 1) {
        p = &D_80144AA8_drones[0];

        if (D_800EC2C4_playerPosX > 0) {
            p++;
        }

        if (p->state == 3) {
            p->state = 4;
            p->timer = 0;
            p->culled = mode;
        }
    } else {
        i = 0;
        p = &D_80144AA8_drones[0];

        for (; i < 2; i++) {
            if (p->state == 3) {
                p->state = 4;
                p->timer = 0;
                p->culled = 1;
            }

            p++;
        }
    }
}
