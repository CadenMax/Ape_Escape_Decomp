#include "ctx.h"

typedef struct Thing {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Thing;

extern u16 D_800AE9D0;
extern u8 D_800B1D08[];
extern void Effect_Spawn_80069918(int, SVECTOR *);
extern void func_800702E4(SVECTOR *, u8 *, int, int, SVECTOR *);

void func_8013D000(Thing *e, s32 dx, s32 dy, s32 dz) {
    SVECTOR pos;
    SVECTOR rot;
    s32 i;

    pos.vx = e->unk24 + dx;
    pos.vy = e->unk28 + dy;
    pos.vz = e->unk2C + dz;
    Effect_Spawn_80069918(0x113, &pos);
    for (i = 0; i < 3; i++) {
        rot.vx = ((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 4) & 0xFF0;
        rot.vy = ((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 4) & 0xFF0;
        rot.vz = ((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 4) & 0xFF0;
        func_800702E4(&pos, D_800B1D08, 1, i * 2, &rot);
    }
}
