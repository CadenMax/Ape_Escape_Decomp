#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} Vec3s;

extern u8 D_801449D8_slamChunks[];
extern u8 D_801449F0_slamRings[];
extern u16 D_800AE9D0_rand1;

extern void Effect_SpawnChunks_80070310(Vec3s *, void *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern void Effect_GroundImpact_8006B5D0(s16, s16, s16);
extern void Effect_SpawnRings_800702E4(Vec3s *, void *, s32, s32, s32);
extern void Items_Drop_80083B78(s32, Vec3s *, s32, s32);

void ZakoAI_Type1E_SlamFX_801400B4(Zako *arg0, s32 arg1) {
    Vec3s sp18;
    Vec3s *temp_s0;

    temp_s0 = (Vec3s *) arg0->attach0;
    sp18.x = temp_s0->x;
    sp18.y = arg0->posY - 0x5A;
    sp18.z = temp_s0->z;
    Effect_SpawnChunks_80070310(&sp18, D_801449D8_slamChunks);
    Obj_PlaySE_80055424(arg0, 0x79);
    Zako_ShakeCamera_800553EC(arg0, 2);
    Effect_GroundImpact_8006B5D0(temp_s0->x, temp_s0->y, temp_s0->z);
    if (arg1 != 0) {
        Effect_SpawnRings_800702E4(&sp18, &D_801449F0_slamRings[0], 1, 0, 0);
        Effect_SpawnRings_800702E4(&sp18, &D_801449F0_slamRings[0x54], 1, 0, 0);
        Effect_SpawnRings_800702E4(&sp18, &D_801449F0_slamRings[0xA8], 1, 0, 0);
    }
    D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
    if ((D_800AE9D0_rand1 >> 8) & 1) {
        Items_Drop_80083B78(1, &sp18, 3, 0);
    }
}
