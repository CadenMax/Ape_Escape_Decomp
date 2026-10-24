// card_now_working.c: the "Now working." placeholder screen, 0x8013C600-0x8013C7D8, CardMenu_NowWorking_8013C600
// (1 function). One of the developers' original files, recovered from the link layout: it starts right after the
// data of the object before it (0x8013C4FC-0x8013C600): this linker places each object's rodata, data and bss right
// behind its code, as Sony's LIBMCX objects in bns.00E000 show, so data between two runs of code ends an object; its
// own data (the clear rectangle and its two strings, 0x8013C7D8-0x8013C810) follows it and closes it
// (build/tu-map/bns.tsv). The disassembly carried the function as data words until 2026-10-24
// (docs/hidden-code.md). The file name is ours: no string in the module names a source file. One setting builds
// the whole file: GCC 2.8.1 -O2 -G0 with maspsx, pinned (tools/compiler_assignments.json).
#include "ctx.h"
#include "game.h"
#include "pad.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;
extern Unk8 D_8013C7E0_clearRect;
extern u8 D_8013C7E8_nowWorking[];         // "Now working.\n"
extern u8 D_8013C7F8_pushStart[];          // "Push START key.\n"

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void ClearImage(void *, s32, s32, s32);
extern void DrawSync(s32);
extern void VSync(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern void DebugText_SetPosThunk_8008CD40(s32, s32);
extern void DebugText_PrintfForced_8008CCDC(u8 *, ...);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Sound_PlaySE_800878D0(s32);

// No static reference (no jal or address word for 0x8013C600 in bns.00E000 or main). Clears the screen to dark
// blue and prints "Now working." / "Push START key." with the debug text until Start (pad bit 0x800) is held, then
// plays SE 2.
s32 CardMenu_NowWorking_8013C600(void) {
    Unk8 rect;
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

        if (D_800E53E0_pad.held & 0x800) {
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
