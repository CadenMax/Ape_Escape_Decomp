// zako_debug.c: the minor enemies' debug tools: kill every enemy that has a collider, set every enemy's life (the
// ZAKO menu's callback), the ZAKO debug menu (D_800AF670_zakoMenuItems) and its area display (search and territory
// circles, view cones, paths) with a box marker, 0x80058720-0x800592F4, Zako_KillAllWithCollider ..
// Zako_DebugDrawBox in address order. The end of one of the developers' original files, recovered from the link
// layout: nop padding closes its text (2 words before 0x80059300), and its rodata starts on a 16-byte boundary after
// 8 zero bytes, a gap one object never leaves between its own items (GCC aligns strings and tables to 4 or 8 bytes):
// first the ZAKO menu labels (0x800A52F0, the strings of D_800AF670_zakoMenuItems, whose data also starts on a
// 16-byte boundary after 8 zero bytes), then Zako_DebugDrawAreas' own strings (D_800A53D8_strFmtBracketD ..). Where
// the file begins is not proven: the nearest item before that boundary that code owns is zako_ai.c's last jump table
// (jtbl_800A5280, ZakoAI_Type19_80054D00), the 88 functions from ZakoAI_Type50_80054F40 to
// Zako_FacePathPoint_8005868C use no rodata, and nothing pads the text, so the cut is at one of the 16-byte-aligned
// function starts from 0x80054F40 to 0x80058720; those 88 functions keep their own files until something places it.
// One setting builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float (the loop-invariant hoisting pin, which
// Zako_DebugDrawAreas needs) with GNU as (tools/compiler_assignments.json).
#include "ctx.h"
#include "zako.h"
#include "game.h"

// A ZAKO debug menu item (D_800AF670_zakoMenuItems), 0x24 bytes.
typedef struct ZakoMenuItem {
    u8 unk0[0x24];
} ZakoMenuItem;

// An ordering-table entry or a primitive's tag: the next packet's address and the packet length in words.
typedef struct {
    u32 addr : 24;
    u32 len : 8;
} Tag;

// A LINE_F2 packet.
typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u32 code;
    s32 xy0;
    s32 xy1;
} Line;

// A draw buffer seen from its ordering table, (DrawBuf *)D_800EC410_game.db[i].ot.
typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

// A POLY_F4 packet.
typedef struct {
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 xy1;
    u32 xy2;
    u32 xy3;
} PolyF4;

extern ZakoCtl D_800E7890_zakoCtl;
extern Zako D_800E6A20_zako[];
extern ZakoMenuItem D_800AF670_zakoMenuItems[];
extern ZakoMenuItem *D_800B0184_debugMenuZakoValue;
extern u8 D_800E78A4_zakoMask[];
extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern char D_800A53D8_strFmtBracketD[];
extern char D_800A53E0_strO[];
extern char D_800A53E4_strDash[];
extern char D_800A53E8_strFmtD[];
extern MATRIX D_800EC3F0_cameraRot;

extern void Zako_Kill_80051EB8(Zako *, s32);
extern void DebugMenu_BindToggle_8007D29C(void *, void *, s32);
extern void DebugMenu_BindValue_8007D240(void *, void *, s32);
extern void DebugMenu_SetCallback_8007D2FC(void *, void *);
extern void DebugText_SetPos_8008C4A0(s32, s32);
extern void DebugText_PrintfForced_8008CCDC(void *, ...);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern s32 RotTransPers(SVECTOR *, s32 *, s32 *, s32 *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);

// ---- Debug commands ------------------------------------------------------

// No callers: when enable != 0 kills (Zako_Kill(o, 0)) every active slot with flags.hasColl (bit 14)
s32 Zako_KillAllWithCollider_80058720(s32 enable) {
    s32 i;
    u32 flags;

    if (enable == 0) {
        return 0;
    }

    for (i = 0; i < D_800E7890_zakoCtl.count; i++) {
        flags = D_800E6A20_zako[i].flags.w;
        if (((flags >> 4) & 1) && ((flags >> 14) & 1)) {
            Zako_Kill_80051EB8(&D_800E6A20_zako[i], 0);
        }
    }

    return 0;
}

s32 Zako_DebugSetLife_800587BC(s32 life) {
    s32 i;

    if (life == 0) {
        return 0;
    }

    for (i = 0; i < D_800E7890_zakoCtl.count; i++) {
        D_800E6A20_zako[i].life = life;
    }

    return 0;
}

// ---- ZAKO debug menu and area display ------------------------------------

void Zako_InitDebugMenu_8005880C(void) {
    ZakoMenuItem *p;
    u8 *t;

    p = D_800AF670_zakoMenuItems;
    t = D_800E78A4_zakoMask;
    D_800B0184_debugMenuZakoValue = p;
    DebugMenu_BindToggle_8007D29C(p++, &t[0], 0);
    DebugMenu_BindValue_8007D240(p++, &t[1], 0);
    p++;
    DebugMenu_BindValue_8007D240(p++, &t[2], 0);
    DebugMenu_BindValue_8007D240(p++, &t[3], 0);
    DebugMenu_BindValue_8007D240(p++, &t[7], 0);
    DebugMenu_BindValue_8007D240(p++, &t[13], 0);
    DebugMenu_BindValue_8007D240(p, &t[4], 0);
    DebugMenu_SetCallback_8007D2FC(p++, Zako_DebugSetLife_800587BC);
    DebugMenu_BindValue_8007D240(p++, &t[10], 0);
    DebugMenu_BindValue_8007D240(p++, &t[12], 3);
    DebugMenu_BindValue_8007D240(p++, &t[11], 0);
    p++;
    DebugMenu_BindValue_8007D240(p++, &t[5], 0);
    DebugMenu_BindValue_8007D240(p++, &t[6], 0);
    DebugMenu_BindValue_8007D240(p++, &t[8], 0);
    DebugMenu_BindValue_8007D240(p, &t[9], 0);
}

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

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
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

// Debug draw (callers gate it on ZAKO debug 'AreaDisp' D_800E78A5_zakoAreaDisp >= 2): flat red POLY_F4 (code 0x29: the semi-transparency bit 0x02 is clear), 2*w wide and h tall standing on pos, oriented by D_800EC3F0_cameraRot and the view matrix
void Zako_DebugDrawBox_800590EC(VECTOR *pos, s32 w, s32 h) {
    SVECTOR v[4];
    u32 sxy[4];
    MATRIX m;
    s32 otz;
    PolyF4 *p;
    Tag *ot;
    s32 idx;

    m = D_800EC3F0_cameraRot;
    v[0].vx = -w;
    v[0].vy = -h;
    v[0].vz = 0;
    v[1].vx = w;
    v[1].vy = -h;
    v[1].vz = 0;
    v[2].vx = -w;
    v[2].vy = 0;
    v[2].vz = 0;
    v[3].vx = w;
    v[3].vy = 0;
    v[3].vz = 0;
    m.t[0] = pos->vx;
    m.t[1] = pos->vy;
    m.t[2] = pos->vz;
    CompMatrix(&D_800E7980_viewMatrix, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    gte_ldv3c(v);
    gte_rtpt();
    gte_stsxy3c(sxy);
    gte_stszotz(&otz);
    gte_ldv0(&v[3]);
    gte_rtps();
    gte_stsxy(&sxy[3]);

    if ((u32)(otz - 1) < 0xFFF) {
        p = (PolyF4 *)D_800EC410_game.prim;
        idx = D_800EC410_game.bufIdx;
        p->tag.len = 5;
        p->c0 = 0x290000FF;
        p->xy0 = sxy[0];
        p->xy1 = sxy[1];
        p->xy2 = sxy[2];
        p->xy3 = sxy[3];
        ot = (Tag *)D_800EC410_game.db[idx].ot;
        p->tag.addr = ot[otz].addr;
        ot[otz].addr = (u32)p;
        p++;
        D_800EC410_game.prim = (u8 *)p;
    }
}
