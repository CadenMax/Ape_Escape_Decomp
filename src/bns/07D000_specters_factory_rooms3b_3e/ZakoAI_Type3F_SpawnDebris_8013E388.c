#include "ctx.h"
#include "zako.h"

typedef struct Deb {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x2C];
    s16 animFrame;                      // 0x5C animation frame (Zako.animFrame offset)
    u8 pad5E[2];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    u8 pad68[8];
    s16 vx;                             // 0x70 velocity; UpdateDebris adds 7 to vy per frame
    s16 vy;                             // 0x72
    s16 vz;                             // 0x74
    s16 rvx;                            // 0x76 added to rx per frame (mod 0x1000)
    s16 rvy;                            // 0x78
    s16 rvz;                            // 0x7A
    s16 rx;                             // 0x7C rotation angles (RotMatrixYXZ)
    s16 ry;                             // 0x7E
    s16 rz;                             // 0x80
    s16 active;                         // 0x82 nonzero = moved and drawn; UpdateDebris clears it when the piece falls below the zako's homeY
} Deb;

extern Deb D_80142008_type3FDebris[6];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern s32 Zako_SetTypeModel_80052058(Deb *, s32);
extern void Zako_GetAnimTable_800520C8(Deb *, s32);

#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)
#define RAND1() (t = D_800AE9D2_rand2 * 5 + 1, D_800AE9D2_rand2 = t, t >> 8)
void ZakoAI_Type3F_SpawnDebris_8013E388(Zako *obj) {
    Deb *p;
    s32 i;
    u16 t;

    for (i = 0; i < 6; i++) {
        p = &D_80142008_type3FDebris[i];
        Zako_SetTypeModel_80052058(p, i + 0x72);
        Zako_GetAnimTable_800520C8(p, i + 0x72);
        p->unk64 = 0x1000;
        p->animFrame = 0;
        p->unk62 = 0;
        p->unk60 = 0;
        p->unk66 = 3;
        p->x = obj->posX + RAND1() - 0x80;
        p->y = obj->posY - RAND1();
        p->z = obj->posZ + RAND1() - 0x80;
        p->vx = (RAND0() - 0x80) / 4;
        p->vz = (RAND0() - 0x80) / 4;
        p->vy = -RAND0() / 4 - 0x40;
        p->rvx = ((u16)(RAND0() % 6U) << 12) / 360;
        p->rvy = ((u16)(RAND0() % 6U) << 12) / 360;
        p->rvz = ((u16)(RAND0() % 6U) << 12) / 360;
        p->rz = 0;
        p->ry = 0;
        p->rx = 0;
        p->active = 2;
    }
}
