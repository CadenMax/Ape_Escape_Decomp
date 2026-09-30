#include "ctx.h"

typedef struct SV8 {
    s16 vx;
    s16 vy;
    s16 vz;
    u8 unk6;
    u8 unk7;
} SV8;

typedef struct Entry {
    s32 unk0;
    SV8 v;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 unk12;
    u8 pad13;
} Entry;

extern u16 D_800AE9D0_rand1;
extern Entry D_801442D0_missiles[];

void TVTower_Boss_LaunchMissile_8013DE7C(SV8 *arg0) {
    Entry *p;
    s32 i;

    for (i = 7; i >= 0; i--) {
        p = &D_801442D0_missiles[i];
        if (p->v.unk6 == 0) {
            { SV8 *d = &D_801442D0_missiles[i].v; *d = *arg0; }
            p->v.unk6 = 1;
            p->v.unk7 = 0x10;
            p->unk12 = 0;
            p->unk0 = 0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unkC = ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk10 = ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unkE = (D_800AE9D0_rand1 >> 9) + 0x60;
            return;
        }
    }
}
