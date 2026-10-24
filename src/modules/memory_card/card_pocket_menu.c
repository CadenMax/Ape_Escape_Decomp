// card_pocket_menu.c: the PocketStation menu loop, 0x8013F660-0x8013FA28, CardMenu_PocketRunMenu_8013F660 ..
// CardMenu_PocketMenuUpdate_8013F838 in address order (2 functions). The decompiled part of one of the developers'
// original files, recovered from the link layout: it starts right after the data of the object before it
// (0x8013EF10-0x8013F660): this linker places each object's rodata, data and bss right behind its code, as Sony's
// LIBMCX objects in bns.00E000 show, so data between two runs of code ends an object (that object's code,
// 0x8013ED44-0x8013EF10, is a function the disassembly carries as data words, not decompiled); the object goes on
// with a function the disassembly carries as data words, 0x8013FA28-0x8013FB38 (not decompiled; 0x8013FA28 is not
// 16-aligned, so it belongs to the same object), and the object's data follows that (build/tu-map/bns.tsv). None of
// its other function starts is 16-aligned, and every object starts 16-aligned here, so nothing inside can begin
// another object. The file name is ours: no string in the module names a source file. One setting builds the whole
// file: GCC 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Tpage;

extern s32 D_8013FB50_pocketMenuCursor;
extern s32 D_8013F2B0_pocketScreen;
extern Game D_800EC410_game;
extern Unk8 D_8013FB40_pocketMenuClearRect;
extern s16 D_8013AF7E_state;
extern s16 D_8013AF8E_fadeState;
extern s16 D_8013AF90_fadeLevel;
extern u8 D_8013FB54_pocketMenuEnabled[];
extern s32 D_800E5548_padRepeat;

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 CardMenu_UpdateFade_8013A64C(void);
extern void func_8014019C(void);
extern s32 CardMenu_YesNoInput_80139F20(void);
extern void CardMenu_DrawMainWindow_80139A54(s32);
extern void CardMenu_DrawBackground_80139A80(void);
extern void DrawSync(s32);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void ClearImage(void *, s32, s32, s32);
extern void CardMenu_PocketDrawMenu_8013FE14(s32, u8 *);
extern void CardMenu_DrawIcon_80139484(s32, s32, s32);
extern void func_8013FA28(s32);
extern void Sound_PlaySE_800878D0(s32);
extern s32 CardMenu_ConfirmPressed_8013A418(void);

s32 CardMenu_PocketMenuUpdate_8013F838(void);

s32 CardMenu_PocketRunMenu_8013F660(void) {
    Unk8 rect;
    s32 screen;
    s32 temp;
    s32 idx;
    s32 i;
    DrawBuffer *p;

    rect = D_8013FB40_pocketMenuClearRect;

    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    i = 0;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0;
    i = 1;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0;

    D_8013AF90_fadeLevel = 0x1E;
    D_800EC410_game.bufIdx = 0;
    D_8013AF8E_fadeState = 0;
    D_8013FB50_pocketMenuCursor = 2;

    while (1) {
        Pad_Update_80013254(2);
        Gfx_SwapBuffers_8005DF78();

        if (CardMenu_UpdateFade_8013A64C() < 0) {
            break;
        }

        temp = CardMenu_PocketMenuUpdate_8013F838();
        if (temp != 0) {
            screen = temp;
            // Repeated stores preserve GCC loop-invariant scheduling.
            D_8013AF8E_fadeState = 2;
            D_8013AF8E_fadeState = 2;
            D_8013AF8E_fadeState = 2;
        }

        DrawSync(0);
        VSync(0);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        PutDispEnv(&D_800EC410_game.db[idx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }

    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);

    if (screen < 0) {
        return -1;
    }

    D_8013F2B0_pocketScreen = screen;
    return 0;
}

s32 CardMenu_PocketMenuUpdate_8013F838(void) {
    CardMenu_PocketDrawMenu_8013FE14(D_8013FB50_pocketMenuCursor, D_8013FB54_pocketMenuEnabled);
    CardMenu_DrawIcon_80139484(0, 0xFE, 0xD8);
    CardMenu_DrawIcon_80139484(1, 0x112, 0xD8);
    ((Tpage *)D_800EC410_game.prim)->len = 1;
    ((Tpage *)D_800EC410_game.prim)->code = 0xE1000217;
    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)D_800EC410_game.prim << 8);
        setaddr24(D_800EC410_game.prim, t);
    }

    D_800EC410_game.prim += sizeof(Tpage);
    func_8013FA28(D_8013FB50_pocketMenuCursor - 2);
    CardMenu_DrawMainWindow_80139A54(4);
    CardMenu_DrawBackground_80139A80();

    if (D_8013AF8E_fadeState != 1) {
        return 0;
    }

    if (D_800E5548_padRepeat == 0x1000) {
        Sound_PlaySE_800878D0(0);
        D_8013FB50_pocketMenuCursor -= 1;
        if (D_8013FB50_pocketMenuCursor < 2) {
            D_8013FB50_pocketMenuCursor = 4;
        }
    }

    if (D_800E5548_padRepeat == 0x4000) {
        Sound_PlaySE_800878D0(0);
        D_8013FB50_pocketMenuCursor += 1;
        if (D_8013FB50_pocketMenuCursor >= 5) {
            D_8013FB50_pocketMenuCursor = 2;
        }
    }

    if (CardMenu_ConfirmPressed_8013A418() != 0) {
        switch (D_8013FB50_pocketMenuCursor) {
        case 2:
            Sound_PlaySE_800878D0(3);
            return -1;
        case 3:
            Sound_PlaySE_800878D0(3);
            return 1;
        case 4:
            Sound_PlaySE_800878D0(3);
            return 2;
        }
    }

    return 0;
}
