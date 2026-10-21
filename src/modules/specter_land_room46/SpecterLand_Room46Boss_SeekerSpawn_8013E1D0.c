#include "ctx.h"
#include "room46boss.h"

extern u16 D_800AE9D0_rand1;
extern Room46BossSeeker D_80141D20_seekers[];

void SpecterLand_Room46Boss_SeekerSpawn_8013E1D0(s16 *pos, s32 type) {
    Room46BossSeeker *p;
    s32 i;

    p = D_80141D20_seekers;
    for (i = 0; i < 8; i++, p++) {
        if (p->state == 0) {
            p->state = 1;
            p->delay = i << 5;
            p->shape = 0;
            p->timer = 0;
            p->pos.vx = pos[0];
            p->pos.vy = pos[1];
            p->pos.vz = pos[2];
            p->vel.vx = 0;
            p->vel.vy = 0;
            p->vel.vz = 0;
            p->limit = 0xFFFF;
            p->knockTimer = 0;
            p->modeTimer = 0;
            p->hp = 2;
            p->mode = type;

            switch (type) {
            case 0:
                break;
            case 2:
                break;
            case 4:
                p->vel.dash = 0;
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                p->vel.dashWait = ((D_800AE9D0_rand1 >> 8) & 0xF) + 8;
                break;
            }

            p->animFrame = 0;
            return;
        }
    }
}
