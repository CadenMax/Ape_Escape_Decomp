#include "ctx.h"

typedef struct Elem {
    s32 unk0;
    s16 x;
    s16 y;
    s16 z;
    u8 state;
    u8 pad;
    s16 vx;
    s16 vy;
    s16 vz;
    u8 pad12[2];
} Elem;

extern Elem D_80144570_groundWaves[];
extern u16 D_800AE9D0_rand1;
extern u8 D_80143718_fxScripts[];

extern void Sound_PlaySE_800878D0(s32);
extern void Effect_SpawnFrom_8006974C(s32, void *, void *, s32);
extern void Effect_SpawnSmoke_8006D5A8(void *);
extern void Camera_Shake_80048A20(s32);
extern void TVTower_AddAttackShape_8013D3EC(Elem *, void *, s32, s32, s32);

void TVTower_Boss_UpdateGroundWaves_8013EE1C(void *arg0) {
    SVECTOR v;
    Elem *p;
    s32 i;
    s32 n;
    s32 played;

    played = 0;
    i = 1;
    p = D_80144570_groundWaves;
    for (; i >= 0; i--, p++) {
        if (p->state == 0) {
            continue;
        }
        p->x += p->vx;
        p->y += p->vy;
        p->z += p->vz;
        switch (p->state) {
        case 1:
            p->vx = p->vx * 31 / 32;
            p->vy += 5;
            if (p->y >= -0x1020) {
                p->y = -0x1020;
                p->vx = 0;
                p->vy = 0;
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                p->vz = -0x30 - ((D_800AE9D0_rand1 >> 8) & 0x1F);
                p->state = 2;
                Sound_PlaySE_800878D0(0x94);
            }
            Effect_SpawnFrom_8006974C(0xCF, &p->x, D_80143718_fxScripts, 0);
            Effect_SpawnSmoke_8006D5A8(&p->x);
            break;
        case 2:
            Camera_Shake_80048A20(0);
            if (p->z < -0x200) {
                p->state = 0;
            }
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            for (n = ((D_800AE9D0_rand1 >> 8) & 1) + 1; n >= 0; n--) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.vx = p->x + (((D_800AE9D0_rand1 >> 8) - 0x80) << 2);
                v.vy = p->y;
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.vz = p->z;
                Effect_SpawnFrom_8006974C(((D_800AE9D0_rand1 >> 8) & 1) + 0xCF, &v, D_80143718_fxScripts, 0);
            }
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            if (((D_800AE9D0_rand1 >> 8) & 0x1F) == 0 && played == 0) {
                played = 1;
                Sound_PlaySE_800878D0(0x95);
            }
            p->x -= 0x280;
            TVTower_AddAttackShape_8013D3EC(p, arg0, 0x100, 0x200, 0x200);
            p->x += 0x280;
            TVTower_AddAttackShape_8013D3EC(p, arg0, 0x100, 0x200, 0x200);
            p->x += 0x280;
            TVTower_AddAttackShape_8013D3EC(p, arg0, 0x100, 0x200, 0x200);
            p->x -= 0x280;
            break;
        }
    }
}
