#include "ctx.h"

typedef struct Thing {
    s32 unk0;
    s16 x;
    s16 y;
    s16 z;
    u8 flag;
    u8 unkB;
    s16 a;
    s16 b;
    s16 c;
    s16 unk12;
} Thing;

typedef struct Tbl {
    s16 f0;
    s16 f1;
    s16 f2;
    s16 f3;
} Tbl;

typedef struct Other {
    s8 pad0[3];
    s8 unk3;
    s16 unk4;
} Other;

extern Thing D_80144570_groundWaves[];
extern Tbl D_80143AA4_groundWaveParams[];
extern Other D_80143EF8_bossCtl;
extern u16 D_800AE9D0_rand1;

extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);

void TVTower_Boss_StartGroundWaves_8013ED18(s16 *arg0) {
    Thing *e;
    Tbl *t;
    s32 i;
    u16 r;

    if (D_80144570_groundWaves[0].flag == 0) {
        i = 1;
        e = D_80144570_groundWaves;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        r = D_800AE9D0_rand1 >> 8;
        t = &D_80143AA4_groundWaveParams[(r * 3) >> 8];
        do {
            e->flag = 1;
            e->x = arg0[0];
            e->y = arg0[1];
            e->z = arg0[2];
            e->a = t->f0;
            e->b = t->f1;
            e->c = t->f2;
            e->unkB = 0;
            t++;
            e++;
            i--;
        } while (i >= 0);
        Camera_Shake_80048A20(1);
        Sound_PlaySE_800878D0(0x8F);
        Sound_PlaySE_800878D0(0x95);
        D_80143EF8_bossCtl.unk4 = -0xBE;
        D_80143EF8_bossCtl.unk3 = 0xF;
    }
}
