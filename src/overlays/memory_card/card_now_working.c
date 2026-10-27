// card_now_working.c: the "Now working." placeholder screen, 0x8013C600-0x8013C7D8, CardMenu_NowWorking_8013C600
// (1 function). One of the developers' original files, recovered from the link layout: it starts right after the
// data of the object before it (0x8013C4FC-0x8013C600): this linker places each object's rodata, data and bss right
// behind its code, as Sony's LIBMCX objects in bns.00E000 show, so data between two runs of code ends an object; its
// own data (the clear rectangle and its two strings, 0x8013C7D8-0x8013C810) follows it and closes it
// (build/tu-map/bns.tsv). The disassembly carried the function as data words until 2026-10-24
// (docs/hidden-code.md). The file name is ours: no string in the overlay names a source file. One setting builds
// the whole file: GCC 2.8.1 -O2 -G0 with maspsx, pinned (tools/compiler_assignments.json).
// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_ClearImage
#define DECLARES_PutDispEnv
#define DECLARES_PutDrawEnv
#include "ctx.h"
#include "game.h"
#include "pad.h"
#include "sound.h"
#include "debug.h"
#include "libgpu.h"
#include "libetc.h"

// Declared as returning void and taking rect as void *, r as s32, g as s32 and b as s32 (Sony's declaration in
// libgpu.h: int ClearImage(RECT *rect, u8 r, u8 g, u8 b)): the shipped code in this file needs it.
extern void ClearImage(void *, s32, s32, s32);

// Declared as returning void and taking env as void * (Sony's declaration in libgpu.h: DISPENV *PutDispEnv(DISPENV
// *env)): the shipped code in this file needs it.
extern void PutDispEnv(void *);

// Declared as returning void and taking env as void * (Sony's declaration in libgpu.h: DRAWENV *PutDrawEnv(DRAWENV
// *env)): the shipped code in this file needs it.
extern void PutDrawEnv(void *);

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern Bytes8 D_8013C7E0_clearRect;
extern u8 D_8013C7E8_nowWorking[];         // "Now working.\n"
extern u8 D_8013C7F8_pushStart[];          // "Push START key.\n"

// No static reference (no jal or address word for 0x8013C600 in bns.00E000 or main). Clears the screen to dark
// blue and prints "Now working." / "Push START key." with the debug text until Start (pad bit 0x800) is held, then
// plays SE 2.
s32 CardMenu_NowWorking_8013C600(void) {
    Bytes8 rect;
    s32 i;
    s32 idx;
    DrawBuffer *p;

    rect = D_8013C7E0_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);

    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    // i = 0 / i = 1 and &db[i], not &db[0] / &db[1]: the constant index changes the code; needed for the byte match
    i = 0;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0x7F;
    i = 1;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0x7F;
    D_800EC410_game.bufIdx = 0;

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        DebugText_SetPosThunk_8008CD40(0x8C, 0x6E);
        DebugText_PrintfForced_8008CCDC(D_8013C7E8_nowWorking);
        DebugText_SetPosThunk_8008CD40(0x82, 0xB4);
        DebugText_PrintfForced_8008CCDC(D_8013C7F8_pushStart);

        if (D_800E53E0_pad.held & PAD_START) {
            break;
        }

        DrawSync(0);
        VSync(0);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        PutDispEnv(&D_800EC410_game.db[idx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }

    Sound_PlaySE_800878D0(2);
    return 0;
}
