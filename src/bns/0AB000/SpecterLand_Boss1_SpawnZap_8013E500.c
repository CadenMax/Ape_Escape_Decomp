#include "ctx.h"

typedef struct {
    SVECTOR unk00;
    s32     unk08;
    SVECTOR unk0C;
    SVECTOR unk14;
    u8      unk1C;
    u8      unk1D;
    s16     unk1E;
    s8      unk20;
    s8      unk21;
} Particle;

extern Particle D_80140AB8_zaps[];
extern u8 D_80140CF8_nextZap;
extern u16 D_800AE9D0_rand1;

void SpecterLand_Boss1_SpawnZap_8013E500(SVECTOR *arg0, s32 arg1, s32 arg2, s8 arg3, s8 arg4) {
    Particle *p;
    u32 r;

    p = &D_80140AB8_zaps[D_80140CF8_nextZap];
    p->unk1C = 8;
    p->unk1D = 1;
    p->unk00 = *arg0;
    p->unk08 = arg1;
    r = D_800AE9D0_rand1 * 5 + 1;
    D_800AE9D0_rand1 = r;
    p->unk1E = (r >> 4) & 0xFF0;
    p->unk20 = arg3;
    p->unk21 = arg4;
    if (arg2 == 0) {
        p->unk0C.vx = 0;
        p->unk0C.vy = 0;
        p->unk0C.vz = 0;
    } else {
        r = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = r;
        p->unk0C.vx = ((r >> 8) & 0x1F) - 0x10;
        r = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = r;
        p->unk0C.vy = ((r >> 8) & 0xF) - 7;
        r = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = r;
        p->unk0C.vz = ((r >> 8) & 0x1F) - 0x10;
    }
    p->unk14 = p->unk0C;
    D_80140CF8_nextZap = (D_80140CF8_nextZap + 1) % 16;
}
