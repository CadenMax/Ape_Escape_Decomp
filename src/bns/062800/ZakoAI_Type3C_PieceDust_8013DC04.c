#include "ctx.h"

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} Vec3us;

extern u16 D_800AE9D0_rand1;
extern u8 D_801449D4_fxScripts[];

extern void Effect_SpawnFrom_8006974C(s32 arg0, void *arg1, void *arg2, s32 arg3);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

#define RND() ((((s32)((u32)(u16)(D_800AE9D0_rand1 = (u16)(D_800AE9D0_rand1 * 5 + 1)) >> 8)) - 0x80) / 4)

void ZakoAI_Type3C_PieceDust_8013DC04(Vec3us *arg0) {
    Vec3us sp10;
    s32 i;

    Effect_SpawnFrom_8006974C(0xC8, arg0, D_801449D4_fxScripts, 0);
    Effect_Spawn_80069918(0x2A, arg0);
    for (i = 0; i < 6; i++) {
        sp10.x = arg0->x + RND();
        sp10.y = arg0->y + RND();
        sp10.z = arg0->z + RND();
        Effect_SpawnFrom_8006974C(0xC8, &sp10, D_801449D4_fxScripts, 0);
        Effect_Spawn_80069918(0x2A, &sp10);
    }
}
