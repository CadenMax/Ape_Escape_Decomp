// boot_modchip.c: the modchip check and its warning screen: the check's CD command sequence, the raw CD command,
// the kanji text and the prohibition sign, 0x80137B70-0x801383CC, Boot_CheckModchip_80137B70 ..
// Boot_DrawProhibitionSign_80138244 in address order (6 functions). One of the developers' original files, recovered
// from the link layout: it starts right after the data of the object before it (0x80136B34-0x80137B70); its object's
// data (0x801383CC-0x801384B0) follows, and this linker puts each object's data right behind its code, so the data
// closes the object (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 2 of its function starts
// could begin an object unseen (16-aligned, no padding before them); none of them shows anything either way, so it is
// one file as far as the layout shows. The file name is ours: no string in the overlay names a source file. It builds in 3 parts
// (docs/build.md), because no single setting of this build reproduces the whole file: most of it with PsyQ 4.1 CC1PSX
// -O2 -G0 -mmips-as and gas; Boot_ShowModchipWarning_80137F48, Boot_DrawProhibitionSign_80138244: GCC 2.7.2 -O2 -G8
// with gas; Boot_DrawKanjiText_80138090: GCC 2.8.1 -O2 -G0 -mhard-float with gas.
// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_exit
#define DECLARES_LoadImage
#define DECLARES_Krom2RawAdd
#include "ctx.h"
#include "libgpu.h"
#include "libetc.h"
#include "libapi.h"

// Declared as taking no arguments (Sony's declaration in libc.h: void exit()): the shipped code in this file needs it.
extern void exit(void);

// Declared as returning void and taking p as u16 * (Sony's declaration in libgpu.h: int LoadImage(RECT *rect, u32 *p)):
// the shipped code in this file needs it.
extern void LoadImage(RECT *, u16 *);

// Declared as `u8 *Krom2RawAdd(s32)` (libapi.h declares `s32 Krom2RawAdd(u32)`): the shipped code in this file needs
// it.
extern u8 *Krom2RawAdd(s32);

typedef struct {
    u8 command;                         // byte written to the CD command register (0x1F801801 with index 0)
    u8 paramCount;                      // parameter bytes written before the command
    u8 responseCount;                   // response bytes read after the command
    u8 unk3;                            // interrupt total to wait for: the loop adds each IRQ type (0x1F801803 & 7) until the sum reaches unk3 (3 or 5 in the table); a last IRQ type of 5 returns -1
} CdCmd;

typedef union { volatile s32 *p; float f; } PF;

typedef struct {
    u32 tag;
    u32 color;
    u32 xy[4];
} Quad;

typedef struct {
    s8 v[4][2];
} Offs;

extern s32 func_800A37F0(u8 *);

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern volatile u8 *D_80138450_cdIndexReg;
extern volatile u8 *D_80138454_cdCmdReg;
extern volatile u8 *D_80138458_cdParamReg;
extern volatile u8 *D_8013845C_cdIrqReg;
extern CdCmd D_80138428_cdCmdTable[];
u8 D_80138460_cdParams[8] = { 0 };
u8 D_80138468_cdResponse[8] = { 0 };
// Ends here: the 0x3C bytes after it are zero and then MIPS instructions (lui/mtc0 writes to cop0 registers,
// ending jr ra) that no jal, name or pointer in any image reaches.
u32 D_801384A0_glyphColor = 0;
// The kanji text Boot_DrawKanjiText_80138090 draws (Shift-JIS, three lines split by \n, then the NUL and a pad byte).
u8 D_801383D0[] = {
    139, 173, 144, 167, 143, 73, 151, 185, 130, 181, 130, 220, 130, 181, 130, 189, 129, 66, 10, 150, 123, 145, 204,
    130, 170, 137, 252, 145, 162, 130, 179, 130, 234, 130, 196, 130, 162, 130, 233, 10, 130, 168, 130, 187, 130,
    234, 130, 170, 130, 160, 130, 232, 130, 220, 130, 183, 129, 66, 0, 0,
};
// Ends here: the 0x14 bytes after it (zeros, then 0x001C7350, 0x01100000) are not part of it; no name, pointer or relocation in any image reaches them.
Offs D_8013840C_signQuadOffsets = { { { 1, 1 }, { -1, 1 }, { 1, -1 }, { -1, -1 } } };
u8 D_80138470_signRingTable[][2] = {
    { 0 }, { 6, 5 }, { 12, 10 }, { 18, 15 }, { 24, 20 }, { 30, 25 }, { 35, 30 }, { 40, 34 }, { 45, 38 },
    { 49, 41 }, { 53, 44 }, { 56, 47 }, { 59, 49 }, { 61, 51 }, { 62, 52 }, { 63, 53 }, { 64, 54 }, { 0 }, { 0 },
    { 0 }, { 0 }, { 0 }, { 0 }, { 0 },
};

// float union: the null pointer then is not the same constant as i = 0, so it gets its own register
// (a plain `volatile s32 *p = 0` shares one); needed for the byte match
static inline void wait4(void) { s32 i; PF u; for (i = 0, u.f = 0; i < 4; i++) *u.p = i; }

void Boot_DrawKanjiText_80138090(u8 *str, RECT *rr);
void Boot_ExpandGlyph_801381D0(u16 *dst, u8 *bits, u32 range, s32 n);
void Boot_DrawProhibitionSign_80138244(void);

s32 Boot_CdRawCommand_80137D1C(s32 cmdIndex);
void Boot_ShowModchipWarning_80137F48(void);

// No static reference (no jal or address word for 0x80137B70 in bns.007000 or main). Runs a fixed sequence of
// D_80138428_cdCmdTable commands through Boot_CdRawCommand: Test (parameter 0x20), Getstat (stop on a status with any
// of bits 0xF0 set; Standby when bit 1 is clear), Setloc (a, b, c), Setmode 1, VSync(3), SeekP, Mute, Play, Test
// (parameter 4), VSync(200), Test (parameter 5). When that last response's second byte is not zero it reads Getstat
// again and, with status bit 0x10 clear, shows the modchip warning (Boot_ShowModchipWarning_80137F48, which never
// returns). Always ends with Pause; returns -1 when any command failed (or bit 0x10 was set), else 0.
s32 Boot_CheckModchip_80137B70(s32 a, s32 b, s32 c) {
    s32 ret = 0;
    s32 unused[2];                      // 8 bytes of frame that no instruction touches; needed for the byte match

    D_80138460_cdParams[0] = 0x20;

    if (Boot_CdRawCommand_80137D1C(5) < 0) {
        ret = -1;
    } else if (Boot_CdRawCommand_80137D1C(0) < 0) {
        ret = -1;
    } else if (D_80138468_cdResponse[0] & 0xF0) {
        ret = -1;
    } else if (!(D_80138468_cdResponse[0] & 2) && Boot_CdRawCommand_80137D1C(1) < 0) {
        ret = -1;
    } else {
        D_80138460_cdParams[0] = a;
        D_80138460_cdParams[1] = b;
        D_80138460_cdParams[2] = c;

        if (Boot_CdRawCommand_80137D1C(2) < 0) {
            ret = -1;
        } else {
            D_80138460_cdParams[0] = 1;

            if (Boot_CdRawCommand_80137D1C(4) < 0) {
                ret = -1;
            } else {
                VSync(3);

                if (Boot_CdRawCommand_80137D1C(3) < 0 || Boot_CdRawCommand_80137D1C(6) < 0
                    || Boot_CdRawCommand_80137D1C(7) < 0) {
                    ret = -1;
                } else {
                    D_80138460_cdParams[0] = 4;

                    if (Boot_CdRawCommand_80137D1C(8) < 0) {
                        ret = -1;
                    } else {
                        VSync(200);
                        D_80138460_cdParams[0] = 5;

                        if (Boot_CdRawCommand_80137D1C(8) < 0) {
                            ret = -1;
                        } else if (D_80138468_cdResponse[1] != 0) {
                            if (Boot_CdRawCommand_80137D1C(0) < 0 || (D_80138468_cdResponse[0] & 0x10)) {
                                ret = -1;
                            } else {
                                Boot_ShowModchipWarning_80137F48();
                            }
                        }
                    }
                }
            }
        }
    }

    if (Boot_CdRawCommand_80137D1C(9) < 0) {
        ret = -1;
    }

    return ret;
}

// Sends command D_80138428_cdCmdTable[cmdIndex] straight to the CD registers and reads its response.
// Called only by Boot_CheckModchip_80137B70.
s32 Boot_CdRawCommand_80137D1C(s32 cmdIndex) {
    s32 cmd = cmdIndex; // copy of the argument: naming the parameter cmd moves it from t0 to t1; needed for the byte match
    s32 i;
    s32 n;
    u8 st;
    u8 cnt;
    s32 ret;
    s32 t;
    s32 u;

    *D_80138450_cdIndexReg = 1;
    *D_8013845C_cdIrqReg = 7;
    wait4();
    *D_80138450_cdIndexReg = 1;
    *D_80138458_cdParamReg = 0x18; // with index 1 the parameter port is the interrupt-enable register
    *D_80138450_cdIndexReg = 0;

    for (i = 0; i < D_80138428_cdCmdTable[cmd].paramCount; i++) {
        *D_80138458_cdParamReg = D_80138460_cdParams[i];
    }

    *D_80138450_cdIndexReg = 0;
    st = 0;
    *D_80138454_cdCmdReg = D_80138428_cdCmdTable[cmd].command;
    n = 0;
    cnt = D_80138428_cdCmdTable[cmd].unk3;
    while (n < cnt) {
        *D_80138450_cdIndexReg = 1;

        for (;;) {
            t = *D_8013845C_cdIrqReg & 7;
            u = *D_8013845C_cdIrqReg & 7;
            st = t;

            if (t == u) break;
        }

        if (st != 0) {
            n += st;
            *D_80138450_cdIndexReg = 1;
            *D_8013845C_cdIrqReg = 7;
            wait4();
        }
    }

    // ret flag rather than returning inside `if (st == 5)`: the direct form is 4 instructions shorter
    ret = 0;

    if (st == 5) {
        ret = -1;
    }

    if (ret < 0) {
        *D_80138450_cdIndexReg = 1;
        *D_80138458_cdParamReg = 0x1F;
        return -1;
    }

    for (i = 0; i < D_80138428_cdCmdTable[cmd].responseCount; i++) {
        D_80138468_cdResponse[i] = *D_80138454_cdCmdReg; // read back, the command port is the response FIFO
    }

    *D_80138450_cdIndexReg = 1;
    *D_80138458_cdParamReg = 0x1F;
    return 0;
}

// No static caller (see Boot_CdRawCommand); ends in exit().
void Boot_ShowModchipWarning_80137F48(void) {
    DRAWENV draw;
    DISPENV disp;
    u32 prim[3];
    RECT r;
    s32 i;

    ResetGraph(3);
    StopCallback();
    ResetGraph(0);
    SetDefDrawEnv(&draw, 0, 0, 0x140, 0xF0);
    SetDefDispEnv(&disp, 0, 0, 0x140, 0xF0);
    {
        s32 m = GetVideoMode();
        s32 one = 1;
        if (m == one) {
            disp.screen.y = 0x11;
        }

        draw.isbg = one;
    }

    draw.r0 = 0;
    draw.g0 = 0;
    draw.b0 = 0;
    PutDrawEnv(&draw);
    PutDispEnv(&disp);
    prim[0] = 0x2000000;
    prim[1] = 0xE6000002; // mask command with bit 1 (draw only over pixels whose mask bit is clear): Sony's
                          // header has no macro for it, its setDrawStp sets only bit 0
    prim[2] = 0;
    DrawPrim(prim);
    D_801384A0_glyphColor = 0xFFFF;

    for (i = 0; i < 2; i++) {
        r.x = i + 0x50;
        r.h = 0xF;
        r.w = 0x10;
        r.y = i + 0x5C;
        Boot_DrawKanjiText_80138090(D_801383D0, &r);
        D_801384A0_glyphColor = 0x8000;
    }

    Boot_DrawProhibitionSign_80138244();
    SetDispMask(1);
    exit();
}

void Boot_DrawKanjiText_80138090(u8 *str, RECT *rr) {
    u16 buf[0x100];
    s32 len;
    u8 *s;
    s32 x0;
    struct { u8 *p; s32 z; } __attribute__((aligned(8))) font;
    s32 range;
    s32 n;
    RECT *r;

    s = str;
    r = rr;
    len = func_800A37F0(s);
    x0 = r->x;

    for (; s < str + len; s++) {
        if (*s == '\n') {
            r->x = x0;
            r->y += r->h + 3;
            continue;
        }

        if (*s & 0x80) {
            s32 hi = *s++;
            range = 7;
            n = 0x1E;
            font.z = 0;
            font.p = Krom2RawAdd(*s | (hi << 8));
        }

        DrawSync(0);
        Boot_ExpandGlyph_801381D0(buf, font.p, range, n);
        LoadImage(r, buf);
        r->x++;
        LoadImage(r, buf);
        { s16 w = r->w; r->x += w; }
    }
}

void Boot_ExpandGlyph_801381D0(u16 *dst, u8 *bits, u32 range, s32 n) {
    s32 i, j;
    s32 hi = range & 0xFFFF;
    s32 lo = range >> 16;

    for (i = 0; i < n; i++, bits++) {
        u16 *p = ((u16 *)&D_801384A0_glyphColor);

        for (j = hi; j >= lo; j--) {
            *dst++ = ((*bits >> j) & 1) ? *p : 0;
        }
    }
}

void Boot_DrawProhibitionSign_80138244(void) {
    Quad q;
    Offs o;
    s32 i, j, k;

    q.tag = 0x5000000;
    q.color = 0x280000FF;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            o = D_8013840C_signQuadOffsets;

            for (k = 0; k < 4; k++) {
                s32 u = (k + 2) >> 2;
                s32 t = i + (k & 1);
                q.xy[k] = ((o.v[j][1] * D_80138470_signRingTable[16 - t][u] + 0x78) << 16) | (o.v[j][0] * D_80138470_signRingTable[t][u] + 0xA0);
            }

            DrawPrim(&q);
        }
    }

    q.xy[0] = 0x500070;
    q.xy[1] = 0x480078;
    q.xy[2] = 0xA800C8;
    q.xy[3] = 0xA000D0;
    DrawPrim(&q);
}
