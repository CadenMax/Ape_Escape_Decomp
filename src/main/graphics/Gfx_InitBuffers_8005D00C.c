#include "ctx.h"

typedef struct {
    u8 unk0[0x16];
    u8 dtd;                             // DRAWENV.dtd (dither), set 1
    u8 unk17;
    u8 isbg;                            // DRAWENV.isbg (clear on draw), set 0
    u8 r0;                              // DRAWENV.r0 background colour
    u8 g0;                              // DRAWENV.g0
    u8 b0;                              // DRAWENV.b0
    u8 unk1C[0x40];
    u8 disp[8];                         // DISPENV at +0x5C (DrawBuffer.disp), passed to SetDefDispEnv
    s16 screenX;                        // DISPENV.screen.x (+0x5C+8), set 4
    s16 screenY;                        // DISPENV.screen.y, set 0x14
    s16 unk68;
    s16 screenH;                        // DISPENV.screen.h, set 0x100
    u8 isinter;                         // DISPENV.isinter, set 0
    u8 unk6D[0x4074 - 0x6D];
    void *primBase;                     // packet area base, 0x801A8000 / 0x801D0000 (DrawBuffer.primBase)
} Unk4078;

typedef struct {
    u8 unk0[0x10];
    Unk4078 subs[2];
} UnkHdr;

extern Unk4078 D_800EC420_gameDb[2];

extern void func_8002FAF0(s32, s32);
extern void func_8002B2A0(void *, s32, s32, s32, s32);
extern void func_8002B360(void *, s32, s32, s32, s32);
extern void func_80028654(s32);

s32 Gfx_InitBuffers_8005D00C(void) {
    UnkHdr *hdr;
    Unk4078 *p0;
    Unk4078 *p1;

    func_8002FAF0(0xC0, 0x80);

    p0 = &D_800EC420_gameDb[0];
    p1 = &D_800EC420_gameDb[1];
    hdr = (UnkHdr *)((u8 *)p0 - 0x10);

    func_8002B2A0(p0, 0, 0, 0x180, 0x100);
    func_8002B2A0(p1, 0, 0x100, 0x180, 0x100);
    func_8002B360(p0->disp, 0, 0x100, 0x180, 0x100);
    func_8002B360(p1->disp, 0, 0, 0x180, 0x100);

    hdr->subs[0].dtd = hdr->subs[1].dtd = 1;
    hdr->subs[0].screenX = hdr->subs[1].screenX = 4;
    hdr->subs[0].screenY = hdr->subs[1].screenY = 0x14;
    hdr->subs[0].isbg = hdr->subs[1].isbg = 0;
    hdr->subs[0].isinter = hdr->subs[1].isinter = 0;
    hdr->subs[0].screenH = hdr->subs[1].screenH = 0x100;
    hdr->subs[0].primBase = (void *)0x801A8000;
    hdr->subs[1].primBase = (void *)0x801D0000;
    p0->r0 = 0;
    p0->g0 = 0;
    p0->b0 = 0;
    p1->r0 = 0;
    p1->g0 = 0;
    p1->b0 = 0;
    func_80028654(1);
    return 0;
}
