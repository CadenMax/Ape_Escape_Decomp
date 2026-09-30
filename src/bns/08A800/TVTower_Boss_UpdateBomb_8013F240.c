#include "ctx.h"

typedef struct Entry {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x5C - 0x30];
    s16 unk5C;
    u8 pad5E[2];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x7A - 0x66];
    s16 vx;
    s16 vy;
    s16 vz;
    u8 state;
    u8 timer;
    u8 pad82[2];
} Entry;

typedef struct Q {
    s32 a[4];
} Q;

extern Entry D_80144598_bomb[];
extern u8 D_80143718_fxScripts[];
extern u8 D_800B1CB4_ringTemplates[];
extern u8 D_801439F4_bombBlastRings[];
extern Q D_80143260_bombScale;

extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void TVTower_DrawActorModel_8013E9C8(Entry *, Q *, s32, s32);
extern void Shadow_Draw_8001F624(s32 *, s32, s32, s32);

void TVTower_Boss_UpdateBomb_8013F240(void) {
    SVECTOR v;
    Q m;
    Entry *e;
    s32 i;
    s32 j;
    s32 c;

    i = 0;
    e = D_80144598_bomb;
    for (; i <= 0; i++, e++) {
        if (e->state == 0) {
            continue;
        }
        switch (e->state) {
        case 1:
            e->x += e->vx;
            e->y += e->vy;
            e->z += e->vz;
            e->vy += 3;
            v.vx = e->x;
            v.vy = e->y;
            v.vz = e->z;
            Effect_Spawn_80069918(5, &v);
            if (e->y >= -0x107F) {
                e->vy = -0x19;
                e->y = -0x1080;
                e->state = 2;
                v.vy = -0x1000;
                for (j = 0; j < 30; j++) {
                    Effect_SpawnFrom_8006974C(0xD6, &v, D_80143718_fxScripts, 0);
                }
                Effect_SpawnRings_800702E4(&v, D_800B1CB4_ringTemplates, 1, 4, 0);
                Camera_Shake_80048A20(1);
                Sound_PlaySE_800878D0(0x9C);
            }
            break;
        case 2:
            e->x += e->vx;
            e->y += e->vy;
            e->z += e->vz;
            e->vy += 5;
            v.vx = e->x;
            v.vy = e->y;
            v.vz = e->z;
            if (e->y >= -0x107F) {
                e->y = -0x1080;
                v.vy = -0x1000;
                for (j = 0; j < 16; j++) {
                    Effect_SpawnFrom_8006974C(0xD6, &v, D_80143718_fxScripts, 0);
                }
                e->vy = -e->vy / 3;
                if (e->vy >= -0x13) {
                    e->state = 3;
                    e->timer = 0;
                }
            }
            break;
        case 3:
            v.vx = e->x;
            v.vy = -0x1080;
            v.vz = e->z;
            if (e->timer >= 0x2E) {
                for (j = 0; j < 60; j++) {
                    Effect_SpawnFrom_8006974C(0xD5, &v, D_80143718_fxScripts, 0);
                }
                Effect_SpawnGlow_8006EDD8(&v, 0, 0x578, 0);
                Effect_SpawnGlow_8006EDD8(&v, 0, 0x384, 4);
                Effect_SpawnRings_800702E4(&v, D_801439F4_bombBlastRings, 1, 6, 0);
                Effect_SpawnRings_800702E4(&v, D_801439F4_bombBlastRings + 0x54, 1, 0, 0);
                Effect_Spawn_80069918(0x109, &v);
                Sound_PlaySE_800878D0(0x80);
                Sound_PlaySE_800878D0(0x6C);
                Sound_PlaySE_800878D0(0x95);
                Camera_Shake_80048A20(2);
                e->state = 4;
                e->timer = 0;
            }
            break;
        case 4:
            if (e->timer >= 0x29) {
                e->state = 0;
            }
            break;
        }
        e->timer++;
        if ((u32)(e->state - 1) < 3) {
            e->unk5C = 0;
            m = D_80143260_bombScale;
            c = 0;
            if (e->state == 3 && (e->timer & 1)) {
                c = 0x141E80;
            }
            e->unk60 = 0;
            e->unk62 = 0;
            e->unk64 = 0x1000;
            TVTower_DrawActorModel_8013E9C8(e, &m, c, 0);
            Shadow_Draw_8001F624(&e->x, -0x1010, 0x100, 0);
        }
    }
}
