#include "ctx.h"
#include "tvtowerboss.h"

typedef struct Tbl {
    s16 f0;
    s16 f1;
    s16 f2;
    s16 f3;
} Tbl;

extern TVBossGroundWave D_80144570_groundWaves[];
extern Tbl D_80143AA4_groundWaveParams[];
extern TVBossCtl D_80143EF8_bossCtl;
extern u16 D_800AE9D0_rand1;

extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);

void TVTower_Boss_StartGroundWaves_8013ED18(s16 *pos) {
    TVBossGroundWave *e;
    Tbl *t;
    s32 i;
    u16 r;

    if (D_80144570_groundWaves[0].state == 0) {
        i = 1;
        e = D_80144570_groundWaves;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        r = D_800AE9D0_rand1 >> 8;
        t = &D_80143AA4_groundWaveParams[(r * 3) >> 8];
        do {
            e->state = 1;
            e->x = pos[0];
            e->y = pos[1];
            e->z = pos[2];
            e->vx = t->f0;
            e->vy = t->f1;
            e->vz = t->f2;
            e->unkB = 0;
            t++;
            e++;
            i--;
        } while (i >= 0);

        Camera_Shake_80048A20(1);
        Sound_PlaySE_800878D0(0x8F);
        Sound_PlaySE_800878D0(0x95);
        D_80143EF8_bossCtl.camKick = -0xBE;
        D_80143EF8_bossCtl.camKickTime = 0xF;
    }
}
