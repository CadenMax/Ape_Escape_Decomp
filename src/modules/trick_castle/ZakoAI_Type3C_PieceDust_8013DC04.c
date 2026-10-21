#include "ctx.h"

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} Vec3us;

extern u16 D_800AE9D0_rand1;
extern u8 D_801449D4_effectScripts[];

extern void Effect_SpawnFrom_8006974C(s32 arg0, void *arg1, void *arg2, s32 arg3);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

#define RND() ((((s32)((u32)(u16)(D_800AE9D0_rand1 = (u16)(D_800AE9D0_rand1 * 5 + 1)) >> 8)) - 0x80) / 4)

void ZakoAI_Type3C_PieceDust_8013DC04(Vec3us *pos) {
    Vec3us dust;
    s32 i;

    Effect_SpawnFrom_8006974C(0xC8, pos, D_801449D4_effectScripts, 0);
    Effect_Spawn_80069918(0x2A, pos);

    for (i = 0; i < 6; i++) {
        dust.x = pos->x + RND();
        dust.y = pos->y + RND();
        dust.z = pos->z + RND();
        Effect_SpawnFrom_8006974C(0xC8, &dust, D_801449D4_effectScripts, 0);
        Effect_Spawn_80069918(0x2A, &dust);
    }
}
