#include "ctx.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x60];
    u16 unk60;
    u8 pad62[0x16];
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
    u32 tpage;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
    u32 c2;
    u32 xy2;
} PolyG3T;

typedef struct {
    s16 vx, vy, vz, pad;
} Vec8;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x5E - 0x3C];
    u16 unk5E;
} Player;

typedef struct {
    s16 x, y, z;
    s8 life;
    u8 pad7;
    s8 dx, dy, dz;
    u8 padB;
} Spark;

typedef struct {
    s32 otz;
    s32 sxy[3];
    Vec8 v[3];
} Scr;

extern GfxCtx D_800EC410;
extern Player D_800EC2A0_player;
extern Spark D_800BAF60[8];
extern MATRIX D_800E7980_viewMatrix;
extern void func_800A3820(void *, s32, s32);
extern void func_8006E13C(Vec8 *, Vec8 *, s32);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

void func_8006E220(void) {
    Vec8 sp10;
    Vec8 sp18;
    Vec8 sp20;
    Scr *scr = (Scr *)0x1F800000;
    Spark *e;
    PolyG3T *p;
    Tag *ot;
    s32 i, j;
    s32 s;

    if (D_800EC2A0_player.unk5E == 6) {
        func_800A3820(&sp18, 0, 8);
        sp18.vx = D_800EC2A0_player.unk24;
        sp18.vy = D_800EC2A0_player.unk28;
        sp18.vz = D_800EC2A0_player.unk2C;
        sp10 = sp18;
        func_800A3820(&sp20, 0, 8);
        sp20.vx = -D_800EC2A0_player.unk30;
        sp20.vz = -D_800EC2A0_player.unk38;
        sp18 = sp20;
        func_8006E13C(&sp10, &sp18, 0);
    }
    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    p = (PolyG3T *)D_800EC410.prim;
    ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
    for (i = 7; i >= 0; i--) {
        e = &D_800BAF60[i];
        if (e->life == 0) {
            continue;
        }
        e->x += e->dx;
        e->y += e->dy;
        e->z += e->dz;
        s = e->life + 1;
        e->life--;
        scr->v[0].vx = e->x - s;
        scr->v[0].vy = e->y - s;
        scr->v[0].vz = e->z - s;
        scr->v[1].vx = e->x + s;
        scr->v[1].vy = e->y + s;
        scr->v[1].vz = e->z + s;
        scr->v[2].vx = e->x + e->dx * 6;
        scr->v[2].vy = e->y + e->dy * 6;
        scr->v[2].vz = e->z + e->dz * 6;
        for (j = 2; j > 0; j--) {
            gte_ldv3c(scr->v);
            gte_rtpt();
            gte_stsxy3c(scr->sxy);
            gte_stszotz(&scr->otz);
            if ((u32)(scr->otz - 1) < 0xFFF) {
                p->tag.len = 7;
                p->tpage = 0xE1000220;
                p->c0 = 0x336E5A3C;
                p->c1 = 0x6E5A3C;
                p->c2 = 0;
                p->xy0 = scr->sxy[0];
                p->xy1 = scr->sxy[1];
                p->xy2 = scr->sxy[2];
                p->tag.addr = ot[scr->otz].addr;
                ot[scr->otz].addr = (u32)p;
                scr->v[0].vx = D_800BAF60[i].x + s;
                scr->v[1].vx = D_800BAF60[i].x - s;
                scr->v[0].vy = D_800BAF60[i].y + s;
                scr->v[1].vy = D_800BAF60[i].y - s;
                p++;
            }
        }
    }
    D_800EC410.prim = (u8 *)p;
}
