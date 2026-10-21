#include "ctx.h"
#include "room56boss.h"

extern Room56BossDrone D_80144AA8_drones[];
extern u8 D_80143F00_effectScripts[];
extern void Effect_Spawn_80069918(int, void *);
extern void Effect_SpawnGlow_8006EDD8(void *, int, int, int);
extern void Effect_SpawnFrom_8006974C(int, void *, void *, int);
extern void Sound_PlaySE_800878D0(int);

void SpecterLand_Room56Boss_ExplodeDrones_8013F9FC(void) {
    s32 i;
    s32 j;
    Room56BossDrone *p;

    i = 0;
    p = D_80144AA8_drones;
    do {
        Effect_Spawn_80069918(0x102, &p->base);
        Effect_SpawnGlow_8006EDD8(&p->base, 0, 0x200, 0);

        for (j = 0; j < 0xC; j++) {
            Effect_SpawnFrom_8006974C(0xCD, &p->base, D_80143F00_effectScripts, 0);
        }

        i++;
        p++;
    } while (i < 2);

    Sound_PlaySE_800878D0(0xBA);
}
