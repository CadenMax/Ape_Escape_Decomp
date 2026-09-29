#include "ctx.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    s32 frame;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

typedef struct {
    Tag tag;
    u32 c0;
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
} PolyFT4;

typedef struct {
    u8 pad0[0x1C];
    SVECTOR v1C;
    s32 x;
    s32 y;
    s32 z;
    s32 vx;
    s32 unk34;
    s32 vz;
    u8 pad3C[0xF2 - 0x3C];
    s8 unkF2;
} Player;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
} Info;

typedef struct {
    s16 x, y, z;
    union {
        u16 w;
        struct {
            u8 timer:5;
            u8 size:3;
            u8 rest;
        } b;
    } f;
} Part;

typedef struct {
    s32 seed;
    s32 otz;
    s32 sxy;
    s32 pad0C;
    s32 dx;
    s32 unk14;
    s32 dz;
    SVECTOR v;
    s32 flag;
    s32 rad;
} Scr;

extern GfxCtx D_800EC410;
extern Player D_800EC2A0_player;
extern Info D_800F51E0_gadgets;
extern Part D_800F4F90[];
extern u16 D_800AE9D0;
extern MATRIX D_800E7980_viewMatrix;
extern s32 func_8005DCA8(void);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

void func_8006DB58(void) {
    Scr *scr = (Scr *)0x1F800000;
    Part *p;
    PolyFT4 *prim;
    Tag *ot;
    s32 i;
    s32 a;
    s32 xy;
    s32 sy;
    s32 k;
    s32 w, h;
    s32 x0, y0;

    if (D_800EC2A0_player.unkF2 != 4) {
        return;
    }
    if (func_8005DCA8() == 0) {
        return;
    }
    scr->flag = 0;
    if (D_800F51E0_gadgets.unk4 != 1) {
        scr->flag = 1;
    }
    scr->dx = D_800EC2A0_player.vx * 2 / 3;
    scr->dz = D_800EC2A0_player.vz * 2 / 3;
    scr->seed = D_800AE9D0;
    scr->unk14 = D_800EC2A0_player.unk34;
    scr->v = D_800EC2A0_player.v1C;
    scr->rad = D_800F51E0_gadgets.unk8 / 6 + 0x5A;
    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    p = D_800F4F90;
    prim = (PolyFT4 *)D_800EC410.prim;
    ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
    for (i = 39; i >= 0; i--, p++) {
        if ((p->f.w & 0x1F) == 0) {
            if (scr->flag != 0) {
                continue;
            }
            p->f.b.timer = ((scr->seed = scr->seed * 5 + 1) & 7) + 3;
            a = (scr->seed = scr->seed * 5 + 1) & 0xFFF;
            p->x = D_800EC2A0_player.x + func_8002FC40(a) * scr->rad / 4096;
            p->y = scr->v.vy;
            p->z = D_800EC2A0_player.z + func_8002FB70(a) * scr->rad / 4096;
            p->f.b.size = ((scr->seed = scr->seed * 5 + 1) & 1) + 1;
        } else {
            p->f.b.timer--;
            if (p->f.b.timer < 3) {
                p->f.b.size = 3;
            }
            p->x += scr->dx;
            p->y = scr->v.vy;
            p->z += scr->dz;
        }
        gte_ldv0(p);
        gte_rtps();
        gte_stsxy(&scr->sxy);
        gte_stszotz(&scr->otz);
        xy = scr->sxy;
        if ((u32)((s16)xy + 0x20) >= 0x1C1) {
            continue;
        }
        sy = xy >> 16;
        if (sy < -0x20) {
            continue;
        }
        if (sy > 0x120) {
            continue;
        }
        if ((u32)(scr->otz - 1) >= 0xFFF) {
            continue;
        }
        k = p->f.b.size * scr->otz;
        if (k == 0) {
            continue;
        }
        w = 0x3D80 / k;
        h = 0x30B0 / k;
        x0 = xy & 0xFFFF;
        x0 -= w / 2;
        y0 = sy - h / 2;
        scr->sxy = (y0 << 16) | (x0 & 0xFFFF);
        prim->tag.len = 9;
        prim->c0 = 0x2F000000;
        prim->xy0 = scr->sxy;
        prim->xy1 = (y0 << 16) | (x0 + w);
        prim->xy2 = ((y0 + h) << 16) | (x0 & 0xFFFF);
        prim->xy3 = ((y0 + h) << 16) | (x0 + w);
        prim->uv0 = 0x7E2C4800;
        prim->uv1 = 0x7C4817;
        prim->uv2 = 0x5F00;
        prim->uv3 = 0x5F17;
        prim->tag.addr = ot[scr->otz].addr;
        ot[scr->otz].addr = (u32)prim;
        prim++;
    }
    D_800EC410.prim = (u8 *)prim;
}
