#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad1[0x7A - 0x30];
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    u8 flag;
    u8 unk81;
    u8 pad2[2];
} Entry;

extern Entry D_80144598_bomb[];
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void TVTower_Boss_DropBomb_8013F1B4(SVECTOR *arg0) {
    s32 i;
    Entry *p;

    p = D_80144598_bomb;
    for (i = 0; i < 1; i++) {
        if (p->flag == 0) {
            p->flag = 1;
            p->x = arg0->vx;
            p->y = arg0->vy;
            p->z = arg0->vz;
            p->unk7A = 0;
            p->unk7C = 0;
            p->unk7E = 0;
            p->unk81 = 0;
            Effect_Spawn_80069918(0x113, arg0);
            return;
        }
        p++;
    }
}
