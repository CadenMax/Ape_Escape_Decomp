#include "ctx.h"

typedef struct Unk8013F68C {
    u8 unk00[0x7C];
    u8 unk7C[8];
    u8 unk84;
    u8 pad[0x13];
} Unk8013F68C;

extern Unk8013F68C D_80143AF0_drones[4];

extern void TVTower_BindActorModel_8013D1F0(s32, void *, void *);

void TVTower_Boss_InitDrones_8013F68C(void) {
    s32 i;
    Unk8013F68C *p;
    u8 *q;

    i = 3;
    p = D_80143AF0_drones;
    q = p->unk7C;
    do {
        TVTower_BindActorModel_8013D1F0(2, p, q);
        q[8] = 0;
        i--;
        q += 0x98;
        p++;
    } while (i >= 0);
}
