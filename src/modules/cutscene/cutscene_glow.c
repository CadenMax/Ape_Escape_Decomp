// cutscene_glow.c: the glow command, 0x8013B400-0x8013B93C, Cutscene_CmdDrawGlow_8013B400 alone. One of the
// developers' original files, a one-function file, recovered from the link layout: 2 nop words of padding after
// Cutscene_CmdTvScanlines_8013AFC0 end the object before it; 1 nop word pad it out to a 16-byte boundary, ending
// the object (build/tu-map/bns.tsv). The file name is ours: no string in the module names a source file. One
// setting builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float with gas, pinned for each of its functions
// (tools/compiler_assignments.json).
#include "ctx.h"
#include "inline_n.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag tag;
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
} PolyFT4;

typedef struct {
    SVECTOR v;
    s32 c8;
    s32 cC;
    s32 otz;
    u32 sxy;
} Scratch;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 cmd;                             // packet byte 2: the command number, index into D_8013C21C_cmdHandlers
    u8 colourSel;                       // packet byte 3: picks one of three random r/g/b formulas (0 and default: blue largest; 1: red and green, low blue; 2: red largest)
} Arg0;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern u16 D_8013C800_glowCluts[];

extern void Cutscene_BuildMatrix_801396E4(MATRIX *, s16 *, s32);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 ReadGeomScreen(void);
extern s32 rcos(s32);
extern s32 rsin(s32);

void Cutscene_CmdDrawGlow_8013B400(Arg0 *cmd, s16 *args) {
    MATRIX m;
    Scratch *sp;
    PolyFT4 *p;
    Tag *ot;
    s32 fp;
    s32 ang;
    s32 j;
    s32 k;
    s32 s;
    s32 base;
    s32 e1;
    s32 e2;
    u32 w;
    u32 h;
    s16 sy;
    u16 sx;
    u32 r;
    u32 g;
    u32 b;
    u32 ra;
    u32 rb;
    u32 r4;
    s16 r5;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;

    Cutscene_BuildMatrix_801396E4(&m, args, 1);
    CompMatrix(&D_800E7980_viewMatrix, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    fp = ReadGeomScreen();
    ang = (D_800EC410_game.frame & 0xF) << 8;
    sp = (Scratch *)0x1F800000;
    sp->c8 = (rcos(ang) * 48) >> 12;
    sp->cC = (rsin(ang) * 48) >> 12;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    s = *args;
    p = (PolyFT4 *)D_800EC410_game.prim;

    for (j = 0; j < 4; j++) {
        k = -1;
        for (; k < 2; k += 2) {
            e2 = sp->c8 * j;
            sp->v.vy = 0;
            sp->v.vx = e2 * k;
            sp->v.vz = sp->cC * j * k;
            gte_ldv0(&sp->v);
            gte_rtps();
            gte_stsxy(&sp->sxy);
            gte_stszotz(&sp->otz);
            sx = sp->sxy;
            sy = (s32)sp->sxy >> 16;
            if ((u32)(sp->otz - 1) < 0xFFF && (u16)(sx + 0x20) < 0x1C1 && sy >= -0x20 && sy < 0x121) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                base = j * 3 + (s16)(((D_800AE9D0_rand1 >> 8) & 7) + 2);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                e1 = base + (s32)(((D_800AE9D0_rand1 >> 8) & 0xF) * j) / 4;
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                e2 = base + (s32)(((D_800AE9D0_rand1 >> 8) & 0xF) * j) / 4;
                w = (u32)((((u32)(e2 * s) >> 12) * fp) * 72960) / 92160 / sp->otz;
                e1 = (u32)(e1 * s) >> 12;
                h = (u32)(e1 * fp) / sp->otz;
                r4 = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = r4;
                r4 >>= 8;
                r5 = D_800AE9D2_rand2 * 5 + 1;
                xy0 = ((sy - w) << 16) | (((s16)sx - h) & 0xFFFF);
                xy1 = ((sy - w) << 16) | (((s16)sx + h) & 0xFFFF);
                xy2 = ((sy + w) << 16) | (((s16)sx - h) & 0xFFFF);
                xy3 = ((sy + w) << 16) | (((s16)sx + h) & 0xFFFF);
                D_800AE9D2_rand2 = r5;
                r5 >>= 8;
                ra = r4 & 0x1F;
                rb = r5 & 0x1F;

                switch (cmd->colourSel) {
                case 0:
                default:
                    r = 0x18;
                    g = rb + 0x18;
                    b = ra + 0x40;
                    break;
                case 1:
                    r = ra + 0x28;
                    g = rb + 0x20;
                    b = 0x10;
                    break;
                case 2:
                    r = ra + 0x38;
                    g = 0x14;
                    b = (rb >> 1) + 8;
                    break;
                }

                p->tag.len = 9;
                p->xy0 = xy0;
                p->xy1 = xy1;
                p->xy2 = xy2;
                p->xy3 = xy3;
                r = (r >> 2) + ((r * (5 - j)) >> 2);
                g = (g >> 2) + ((g * (5 - j)) >> 2);
                b = (b >> 2) + ((b * (5 - j)) >> 2);
                p->rgbc = (b << 16) | (g << 8) | r | 0x2E000000;
                p->uv0 = D_8013C800_glowCluts[(j & 3) == 2] << 16;
                p->uv2 = 0x3F00;
                p->uv1 = 0x3B003F;
                p->uv3 = 0x3F3F;
                p->tag.addr = ot[sp->otz].addr;
                ot[sp->otz].addr = (u32)p;
                p++;
            }
        }
    }

    D_800EC414_gamePrim = (u8 *)p;
}
