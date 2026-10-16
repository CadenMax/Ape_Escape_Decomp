#include "ctx.h"
#include "specterboss2.h"

extern Boss2Drone D_80144AA8_drones[];
extern u8 D_80143F00_fxScripts[];
extern void Effect_Spawn_80069918(int, void *);
extern void Effect_SpawnGlow_8006EDD8(void *, int, int, int);
extern void Effect_SpawnFrom_8006974C(int, void *, void *, int);
extern void Sound_PlaySE_800878D0(int);

void SpecterLand_Boss2_ExplodeDrones_8013F9FC(void) {
    s32 i;
    s32 j;
    Boss2Drone *p;

    i = 0;
    p = D_80144AA8_drones;
    do {
        Effect_Spawn_80069918(0x102, &p->base);
        Effect_SpawnGlow_8006EDD8(&p->base, 0, 0x200, 0);
        for (j = 0; j < 0xC; j++) {
            Effect_SpawnFrom_8006974C(0xCD, &p->base, D_80143F00_fxScripts, 0);
        }
        i++;
        p++;
    } while (i < 2);
    Sound_PlaySE_800878D0(0xBA);
}
