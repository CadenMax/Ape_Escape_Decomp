#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} Tag;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u32 code;
    s32 xy0;
    s32 xy1;
} Line;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

extern Game D_800EC410_game;
extern ZakoCtl D_800E7890_zakoCtl;
extern Zako D_800E6A20_zako[];
extern u8 D_800E7980_viewMatrix[];
extern char D_800A53D8_strFmtBracketD[];
extern char D_800A53E0_strO[];
extern char D_800A53E4_strDash[];
extern char D_800A53E8_strFmtD[];

extern void DebugText_SetPos_8008C4A0(s32, s32);
extern void DebugText_PrintfForced_8008CCDC(void *, ...);
extern void SetRotMatrix(void *);
extern void SetTransMatrix(void *);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern s32 RotTransPers(SVECTOR *, s32 *, s32 *, s32 *);

void Zako_DebugDrawAreas_80058974(void) {
    SVECTOR v0;
    SVECTOR v1;
    s32 xy0[1];
    s32 flag;
    s32 xy1[1];
    s32 i;
    ZakoSpawn *e;
    ZakoSpawn *ent;
    s32 y;
    Line *p;
    DrawBuf *b;
    Zako *m;
    s16 a;
    s16 bb;
    s16 c;
    s16 r;
    s16 ang;
    u32 code;
    s32 k;
    s32 t;
    u32 col;
    s32 z;
    s32 rr;
    SVECTOR *pts;

    if (D_800E7890_zakoCtl.areaDisp == 0) {
        return;
    }

    ent = D_800E7890_zakoCtl.spawns;

    for (i = 0; i < D_800E7890_zakoCtl.spawnCount; i++) {
        y = i * 10 + 100;
        e = &ent[i];
        DebugText_SetPos_8008C4A0(0x10, y);
        DebugText_PrintfForced_8008CCDC(D_800A53D8_strFmtBracketD, i);
        DebugText_SetPos_8008C4A0(0x3C, y);

        if (e->spawned == 1) {
            DebugText_PrintfForced_8008CCDC(D_800A53E0_strO);
        } else {
            DebugText_PrintfForced_8008CCDC(D_800A53E4_strDash);
        }

        DebugText_SetPos_8008C4A0(0x4C, y);
        DebugText_PrintfForced_8008CCDC(D_800A53E8_strFmtD, e->spawnCount);
        DebugText_SetPos_8008C4A0(0x64, y);
        DebugText_PrintfForced_8008CCDC(D_800A53E8_strFmtD, e->spawnRadius);
        // t and k are overwritten unread; the copies of i are needed for the byte match
        t = i; k = i;
    }

    SetRotMatrix(D_800E7980_viewMatrix);
    SetTransMatrix(D_800E7980_viewMatrix);
    p = D_800EC410_game.prim;
    b = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    for (i = 0; i < D_800E7890_zakoCtl.count; i++) {
        m = &D_800E6A20_zako[i];
        if (!((m->flags.w >> 4) & 1)) {
            continue;
        }

        a = m->homeX;
        bb = m->homeY;
        c = m->homeZ;

        if (D_800E7890_zakoCtl.areaDisp == 1) {
            col = 0x5028F0;
            r = m->searchRadius;
        } else {
            r = m->areaRadius;
            col = 0x50F028;
        }

        ang = 0;
        v0.vx = a + r;
        v0.vy = bb;
        v0.vz = c;

        for (k = 0; k < 19; k++) {
            ang = (ang + 0xE3) % 0x1000;
            v1.vx = a + rcos(ang) * r / 4096;
            v1.vy = bb;
            v1.vz = c + rsin(ang) * r / 4096;
            z = (RotTransPers(&v0, xy0, &flag, &flag) + RotTransPers(&v1, xy1, &flag, &flag)) / 2;
            if (z > 0 && z < 0x1000) {
                p->len = 3;
                p->code = col | 0x41000000;
                p->xy0 = xy0[0];
                p->xy1 = xy1[0];
                p->addr = b->ot[1].addr;
                b->ot[1].addr = (u32)p;
                p++;
                v0.vx = v1.vx;
                v0.vy = v1.vy;
                v0.vz = v1.vz;
            }
        }

        v0.vx = m->posX;
        v0.vy = m->posY;
        v0.vz = m->posZ;
        t = m->viewAngle / 2 - 0x1000;
        ang = (m->heading - t) % 0x1000;

        for (k = 0; k < 2; k++) {
            v1.vx = v0.vx + rcos(ang) * r / 8192;
            v1.vy = v0.vy;
            v1.vz = v0.vz + rsin(ang) * r / 8192;
            z = (RotTransPers(&v0, xy0, &flag, &flag) + RotTransPers(&v1, xy1, &flag, &flag)) / 2;
            if (z > 0 && z < 0x1000) {
                p->len = 3;
                p->code = 0x4150E6F0;
                p->xy0 = xy0[0];
                p->xy1 = xy1[0];
                p->addr = b->ot[1].addr;
                b->ot[1].addr = (u32)p;
                p++;
                ang = (ang + (0x1000 + D_800E6A20_zako[i].viewAngle)) % 0x1000;
            }
        }

        if (m->pathLen == 0) {
            continue;
        }

        {
        s32 first;
        pts = (SVECTOR *)m->path;
        v0.vx = pts[0].vx;
        v0.vy = pts[0].vy;
        v0.vz = pts[0].vz;
        RotTransPers(&v0, xy0, &flag, &flag);
        first = xy0[0];

        for (k = 1; k < D_800E6A20_zako[i].pathLen; k++) {
            v1.vx = pts[k].vx;
            v1.vy = pts[k].vy;
            v1.vz = pts[k].vz;
            z = RotTransPers(&v1, xy1, &flag, &flag);
            if (z > 0 && z < 0x1000) {
                p->len = 3;
                p->code = 0x41F09E5A;
                p->xy0 = xy0[0];
                p->xy1 = xy1[0];
                p->addr = b->ot[1].addr;
                *(s32 *)(s32)xy0 = xy1[0];
                b->ot[1].addr = (u32)p;
                p++;
                v0 = v1;
            }
        }

        p->len = 3;
        p->code = 0x41A0502D;
        p->xy0 = xy0[0];
        p->xy1 = first;
        p->addr = b->ot[1].addr;
        b->ot[1].addr = (u32)p;
        p++;
        }
    }

    D_800EC410_game.prim = p;
}
