#include "ctx.h"
#include "room53boss.h"
#include "player.h"

extern Room53BossLockOn D_80140D00_lockOns[];
extern Player D_800EC2A0_player;
extern void Sound_PlaySE_800878D0(s32, s32, Player *, s32);

void SpecterLand_Room53Boss_StartLockOn_8013E8E4(void) {
    s32 i = 3;
    Room53BossLockOn *p = D_80140D00_lockOns;
    s32 flag = 1;
    s32 type = 0x1B;
    Player *src = &D_800EC2A0_player;
    s32 alpha = 0x40;

    do {
        i--;

        if (p->active == 0) {
            p->active = flag;
            p->timer = type;
            p->x = src->posX;
            p->y = src->posY - 0x40;
            p->z = src->posZ;
            p->size = alpha;
            Sound_PlaySE_800878D0(0x18, i, src, flag);
            return;
        }

        p++;
    } while (i >= 0);
}
