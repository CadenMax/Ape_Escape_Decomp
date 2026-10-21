#include "ctx.h"
#include "room53boss.h"

extern Room53BossZap D_80140AB8_zaps[];
extern u8 D_80140CF8_nextZap;
extern u16 D_800AE9D0_rand1;

void SpecterLand_Room53Boss_SpawnZap_8013E500(SVECTOR *pos, SVECTOR *to, s32 arg2, s8 arg3, s8 arg4) {
    Room53BossZap *p;
    u32 r;

    p = &D_80140AB8_zaps[D_80140CF8_nextZap];
    p->count = 8;
    p->unk1D = 1;
    p->from = *pos;
    p->to = to;
    r = D_800AE9D0_rand1 * 5 + 1;
    D_800AE9D0_rand1 = r;
    p->seed = (r >> 4) & 0xFF0;
    p->unk20 = arg3;
    p->unk21 = arg4;

    if (arg2 == 0) {
        p->unkC.vx = 0;
        p->unkC.vy = 0;
        p->unkC.vz = 0;
    } else {
        r = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = r;
        p->unkC.vx = ((r >> 8) & 0x1F) - 0x10;
        r = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = r;
        p->unkC.vy = ((r >> 8) & 0xF) - 7;
        r = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = r;
        p->unkC.vz = ((r >> 8) & 0x1F) - 0x10;
    }

    p->unk14 = p->unkC;
    D_80140CF8_nextZap = (D_80140CF8_nextZap + 1) % 16;
}
