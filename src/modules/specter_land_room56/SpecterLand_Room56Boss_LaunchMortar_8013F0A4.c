#include "ctx.h"
#include "room56boss.h"

extern u16 D_800AE9D0_rand1;
extern Room56BossMortar D_80145390_mortars[];
extern void Effect_Spawn_80069918(s32 arg0, s16 *arg1);

void SpecterLand_Room56Boss_LaunchMortar_8013F0A4(Room56BossPart *self) {
    Room56BossMortar *p;
    s32 i;
    u16 r;
    u16 off;
    u8 val;

    p = D_80145390_mortars;
    i = 7;
    val = 1;

    for (; i >= 0; i--, p++) {
        if (p->state == 0) {
            p->state = val;
            r = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = r;
            off = (r >> 8) + 0xFF80;
            p->x = self->tip.vx + off;
            p->y = self->tip.vy;
            r = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = r;
            off = (r >> 8) + 0xFF80;
            p->z = self->tip.vz + off;
            p->vx = 0;
            p->vz = 0;
            r = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = r;
            p->vy = 0xFFA0 - ((r >> 8) & 0x3F);
            Effect_Spawn_80069918(0x112, &p->x);
            return;
        }
    }
}
