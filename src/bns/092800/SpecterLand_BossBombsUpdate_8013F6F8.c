#include "ctx.h"
#include "player.h"

typedef struct {
    s32 w[4];
} Tbl;

typedef struct {
    u8 pad00[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x2C];
    s16 unk5C;
    u8 pad5E[2];
    u8 unk60[0x10];
    u8 unk70[4];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    u8 pad7A[0xA];
    u8 unk84;
    u8 pad85[3];
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    u8 pad8E[2];
} Spark;

extern Tbl D_80141394;
extern Spark D_801418A0_bombs[8];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern u8 D_80141640_fxScripts[];
extern u8 D_80142260_bossBody[];

extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void Camera_Shake_80048A20(s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void SpecterLand_AddHitSphere_8013D890(void *, void *, s32, s32);
extern void func_80030200(void *, void *);
extern void SpecterLand_DrawModel_8013D63C(Spark *, Tbl *, s32);

void SpecterLand_BossBombsUpdate_8013F6F8(void) {
    Tbl t;
    SVECTOR a;
    SVECTOR b;
    s32 i;
    u16 r;
    Spark *p;

    t = D_80141394;
    i = 0;
    p = D_801418A0_bombs;
    for (; i < 8; i++, p++) {
        if (p->unk84 != 0) {
            if (p->z >= -0x1917 || D_800EC2A0_player.posZ - 0x400 < p->z) {
                r = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = r;
                r >>= 8;
                p->unk8A += (r & 3) + 5;
                r = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = r;
                r >>= 8;
                p->unk8C += (r & 1) + 1;
            }
            p->x += p->unk88 + (D_800EC2A0_player.posX - p->x) / 64;
            p->y += p->unk8A;
            p->z += p->unk8C;
            p->unk8A++;
            p->unk8C += 3;
            if (p->y >= -0xA20) {
                a.vx = p->x;
                a.vy = -0xA40;
                a.vz = p->z;
                Effect_Spawn_80069918(0x102, &a);
                Sound_PlaySE_800878D0(0x4D);
                Camera_Shake_80048A20(0);
                p->unk84 = 0;
            }
            b.vx = p->x;
            b.vy = p->y;
            b.vz = p->z + 0x20;
            Effect_SpawnFrom_8006974C(0xCC, &b, D_80141640_fxScripts, 0);
            p->unk74 = p->x;
            p->unk76 = p->y;
            p->unk78 = p->z;
            SpecterLand_AddHitSphere_8013D890(p->unk70, D_80142260_bossBody, 0x50, 0x200);
            func_80030200(&p->unk88, p->unk60);
            p->unk5C = 0;
            SpecterLand_DrawModel_8013D63C(p, &t, 0);
        }
    }
}
