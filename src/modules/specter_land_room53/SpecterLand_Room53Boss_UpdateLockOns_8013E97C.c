#include "ctx.h"
#include "room53boss.h"
#include "game.h"

typedef struct { unsigned addr : 24; unsigned len : 8; } PTag;

typedef struct {
    u32 tag;
    u32 rgbc;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PFT4;

typedef struct {
    u32 tag;
    u32 mode;
    u32 rgbc;
    u32 xy;
    u32 uv;
    u32 wh;
} SprM;

typedef struct {
    u8 pad[0x2C];
    u32 sxy;
} Scr;

typedef union { Scr *p; u32 i; } SP;

extern Room53BossLockOn D_80140D00_lockOns[4];
extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern Room53BossCtl D_801408C0_bossCtl;
extern Room53BossPart D_80140470_bossParts[];
extern u16 D_800AE9D0_rand1;
extern SVECTOR T_80140280;

extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void SpecterLand_Room53Boss_SpawnMissile_8013DE38(void *, Room53BossLockOn *);
extern void Camera_Shake_80048A20(s32);
extern void SpecterLand_Room53Boss_StartShockwave_8013D810(SVECTOR *);

// Each active lock-on marker is drawn at the spot StartLockOn recorded (Spike's position then, not his current one), its size * 3 / 4 per frame; after 0x1B frames SpawnMissile fires a homing missile at that spot, and once the lock-on count exceeds 0x11 + rand(0..7) StartShockwave runs.
void SpecterLand_Room53Boss_UpdateLockOns_8013E97C(void) {
    SVECTOR v;
    SVECTOR tv;
    Room53BossLockOn *e;
    PFT4 *p;
    u32 *ot;
    s32 i;
    s32 j;
    s32 col;
    s32 sz;
    s32 h;
    s32 x0, x1, y0, y1;
    s32 w;
    s16 sx;
    s16 sy;
    s32 u;
    Room53BossCtl *b;
    u8 c;
    Scr *scr = (Scr *)0x1F800000;

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    p = (PFT4 *)D_800EC410_game.prim;
    ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    for (i = 3, e = D_80140D00_lockOns; i >= 0; i--, e++) {
        if (e->active == 0) {
            continue;
        }

        v.vx = e->x;
        v.vy = e->y - 0x80;
        v.vz = e->z;
        gte_ldv0(&v);
        gte_rtps();
        gte_stsxy(&scr->sxy);
        sy = scr->sxy >> 16;
        sx = scr->sxy;
        e->size = e->size * 3 / 4;

        if (e->timer < 9) {
            u = (e->timer & 1) * 96;
        } else {
            u = (e->timer & 2) * 24;
        }

        col = 0x78;
        sz = e->size;

        for (j = 3; j >= 0; j--) {
            if (e->timer >= 20) {
                col = j * 16 + 16;
            } else {
                j = 0;
            }

            ((u8 *)p)[3] = 9;
            p->rgbc = ((col & 0xFF) << 16) | ((col & 0xFF) << 8) | (col & 0xFF) | 0x2E000000;
            h = sz + 0x13;
            y0 = ((s16)sy - h) << 16;
            w = sz + 0x17;
            x0 = (sx - w) & 0xFFFF;
            p->xy0 = y0 | x0;
            x1 = (sx + w) & 0xFFFF;
            p->xy1 = y0 | x1;
            y1 = ((s16)sy + h) << 16;
            p->xy2 = y1 | x0;
            p->xy3 = y1 | x1;
            p->uv0 = ((u16)u + 0x30) | 0x38778000;
            p->uv1 = ((u16)u + 0x5F) | 0x288000;
            p->uv2 = (u + 0x30) | 0xA700;
            p->uv3 = (u + 0x5F) | 0xA700;
            ((PTag *)p)->addr = ((PTag *)&ot[1])->addr;
            ((PTag *)&ot[1])->addr = (u32)p;
            p++;
            sz = sz * 4 / 3;
        }

        if (e->timer < 20 && (e->timer & 1)) {
            SprM *s = (SprM *)p;
            ((u8 *)s)[3] = 5;
            s->mode = 0xE1000208;
            s->rgbc = 0x67000000;
            s->xy = ((sy << 16) + 0xFFE00000) | ((sx - 0x40) & 0xFFFF);
            s->wh = 0x100030;
            s->uv = 0x3877A800;
            ((PTag *)s)->addr = ((PTag *)&ot[1])->addr;
            ((PTag *)&ot[1])->addr = (u32)s;
            p = (PFT4 *)(s + 1);
        }

        if (--e->timer == 0) {
            SpecterLand_Room53Boss_SpawnMissile_8013DE38(D_80140470_bossParts, e);
            b = &D_801408C0_bossCtl;
            e->active = 0;
            b->recoil = 0x10;
            Camera_Shake_80048A20(0);
            c = ++b->lockOnCount;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            if (c > ((D_800AE9D0_rand1 >> 8) & 7) + 0x11) {
                tv = T_80140280;
                b->lockOnCount = 0;
                SpecterLand_Room53Boss_StartShockwave_8013D810(&tv);
            }
        }
    }

    D_800EC410_game.prim = (u8 *)p;
}
