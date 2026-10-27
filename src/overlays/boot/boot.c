// boot.c: the boot sequence (modes 0/1): the boot screens, the controller notice, the disc check,
// 0x80136000-0x80136B34, Boot_Main_80136000 .. Boot_ReadCheckSectors_80136A50 in address order (7 functions). One
// of the developers' original files, recovered from the link layout: it opens the overlay, at its load address; its
// object's data (0x80136B34-0x80137B70) follows, and this linker puts each object's data right behind its code, so
// the data closes the object (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 2 of its function
// starts could begin an object unseen (16-aligned, no padding before them); none of them shows anything either way,
// so it is one file as far as the layout shows. It runs around Boot_CheckLibCrypt_80136920, kept as handwritten
// assembly (Boot_CheckLibCrypt_80136920.s, tools/handwritten_asm.json): C around an inline COP0 block, its own file
// in this tree, part of this one in the original. The file name is ours: no string in the overlay names a source
// file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_PutDispEnv
#define DECLARES_PutDrawEnv
#define DECLARES_SetDefDrawEnv
#define DECLARES_SetDefDispEnv
#define DECLARES_CdIntToPos
#include "ctx.h"
#include "pad.h"
#include "game.h"
#include "libgpu.h"
#include "cd.h"
#include "sound.h"
#include "roommodel.h"
#include "libetc.h"
#include "libgte.h"
#include "boot.h"

// Declared as returning void and taking env as void * (Sony's declaration in libgpu.h: DISPENV *PutDispEnv(DISPENV
// *env)): the shipped code in this file needs it.
extern void PutDispEnv(void *);

// Declared as returning void and taking env as void * (Sony's declaration in libgpu.h: DRAWENV *PutDrawEnv(DRAWENV
// *env)): the shipped code in this file needs it.
extern void PutDrawEnv(void *);

// Declared as returning void and taking env as PsxDrawEnv * (Sony's declaration in libgpu.h: DRAWENV
// *SetDefDrawEnv(DRAWENV *env, int x, int y, int w, int h)): the shipped code in this file needs it.
extern void SetDefDrawEnv(PsxDrawEnv *, s32, s32, s32, s32);

// Declared as returning void and taking env as PsxDispEnv * (Sony's declaration in libgpu.h: DISPENV
// *SetDefDispEnv(DISPENV *env, int x, int y, int w, int h)): the shipped code in this file needs it.
extern void SetDefDispEnv(PsxDispEnv *, s32, s32, s32, s32);

// Declared as returning void and taking p as void * (Sony's declaration in libcd.h: CdlLOC *CdIntToPos(int i, CdlLOC
// *p)): the shipped code in this file needs it.
extern void CdIntToPos(s32, void *);

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern RECT D_80136B40_clearRect;
extern u8 D_80136B50_bootLoadList[];
extern Bytes8 D_80136B48_boxingClearRect;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    void *ptr;
    PsxDrawEnv draw;
    PsxDispEnv disp;
    u32 buf[0xFFE];
} DB;

typedef struct {
    char unk0[4];
} Name;

typedef struct {
    Name name;
    char unk4[20];
} Buf;

typedef struct {
    Name name;
    void *dest;                         // read destination (D_80136B70_checkSectors)
    s32 count;                          // sectors to read (2)
} Entry;

extern void D_80136B70_checkSectors(void);

s32 Boot_ShowScreen1_801362A8(void);
s32 Boot_InitDisplay_80136428(void);
s32 Boot_ShowScreen2_80136538(void);
s32 Boot_ShowPadNotice_801366FC(void);

// Boot sequence, game mode 0 (overlay bns.007000). Loads D_80136B50_bootLoadList, waits until 240 VSyncs
// have passed since entry, clears VRAM, runs the Boot_CheckLibCrypt_80136920 check and Boot_InitDisplay_80136428, then
// Boot_ShowScreen1_801362A8 and Boot_ShowScreen2_80136538 (each starts load-table entry 0 / 6 with
// Load_StartTable_80011104 and waits on it; both lists start with a TIM list, HED files 0x11 / 0x12), then
// Boot_ShowPadNotice_801366FC unless pad 0 reads OK with type nibble 7 (analog), loads load-table entry 0xC,
// and sets mode 0x1A with cutscene 2 (TITLE in docs/cutscenes.md) and demoIdx 4.
s32 Boot_Main_80136000(void) {
    RECT r;
    s32 t;

    r = D_80136B40_clearRect; // dead: all four fields are overwritten before the first ClearImage
    VSync(0);
    t = VSync(-1);
    Load_StartList_80011194((LoadEntry *)D_80136B50_bootLoadList);

    while (Load_Poll_800116C0() == 0) {
        Cd_Manage_800125B8();
        VSync(2);
    }
    while (VSync(-1) - t < 0xF0) {
        VSync(0);
    }

    VSync(0);
    SetDispMask(0);
    ResetGraph(0);
    SetGraphDebug(0);
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0x100;
    ClearImage(&r, 0, 0, 0);
    r.x = 0;
    r.y = 0x100;
    r.w = 0x280;
    r.h = 0x100;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    D_800EC410_game.libCryptFailed = 0;
    Boot_CheckLibCrypt_80136920();
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0x200;
    Boot_InitDisplay_80136428();
    Sound_StopSEResetVolume_80086248();

    if (Boot_ShowScreen1_801362A8() < 0) {
        return 0;
    }

    if (Boot_ShowScreen2_80136538() < 0) {
        return 0;
    }

    if (D_800E5390_padBufs[0].status != 0 || (D_800E5390_padBufs[0].id >> 4) != 7) {
        if (Boot_ShowPadNotice_801366FC() < 0) {
            return 0;
        }
    }

    Sound_StopAndUnload_800870A8(1);
    ClearImage2(&r, 0, 0, 0);
    DrawSync(0);
    Gfx_InitBuffers_8005D00C();
    PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    Load_StartTable_80011104(0, 0xC);

    while (Load_Poll_800116C0() == 0) {
        Cd_Manage_800125B8();
        VSync(2);
    }

    D_800EC410_game.gameMode = GAME_MODE_CUTSCENE;
    D_800EC410_game.cutscene = CUTSCENE_TITLE;
    D_800EC410_game.demoIdx = 4;
    return 0;
}

// Starts D_800A7200_loadTables entry 0 (entries are {file, kind, dest}; entry 0 is HED file 0x11, kind 1 = TIM list
// in Load_HandleFile), then shows it until the list has moved past that file, 0xD3 frames have passed and the
// rest of the list has loaded. Screen 2 does the same with entry 6 (HED file 0x12).
s32 Boot_ShowScreen1_801362A8(void) {
    RECT rect;
    s32 timer;
    s32 loading;

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x280;
    rect.h = 0x100;
    ClearImage2(&rect, 0, 0, 0);
    DrawSync(0);
    rect.x = 0;
    rect.y = 0x100;
    rect.w = 0x280;
    rect.h = 0x100;
    ClearImage2(&rect, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    Load_StartTable_80011104(0, 0);

    D_800EC410_game.bufIdx = 1;
    D_800EC410_game.prim = D_800EC410_game.db[D_800EC410_game.bufIdx].primBase;         // the word after the OT
    PutDispEnv(&D_800EC410_game.db[1].disp);
    timer = -1;
    loading = 1;
    PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();

        if (loading != 0) {
            if (Load_Poll_800116C0() < 0) {
                loading = 0;
            }
        }

        if (D_800E3950_cd.listIdx != 0) {
            if (timer < 0) {
                timer = 0;
            }
        }

        if (timer >= 0) {
            timer++;
            if (timer >= 0xD3) {
                if (loading == 0) {
                    break;
                }
            }
        }

        Cd_Manage_800125B8();
        DrawSync(0);
        VSync(0);
    }

    return 0;
}

s32 Boot_InitDisplay_80136428(void) {
    PsxDrawEnv *draw0;
    PsxDrawEnv *draw1;
    DB *db;

    SetGeomOffset(0xC0, 0x80);

    draw0 = &D_800EC420_gameDb;
    SetDefDrawEnv(draw0, 0, 0, 0x280, 0x200);
    draw1 = (PsxDrawEnv *)((u8 *)draw0 + sizeof(DB));
    SetDefDrawEnv(draw1, 0, 0, 0x280, 0x200);
    SetDefDispEnv((PsxDispEnv *)(draw0 + 1), 0, 0, 0x280, 0x200);
    SetDefDispEnv((PsxDispEnv *)(draw1 + 1), 0, 0, 0x280, 0x200);

    db = (DB *)((u8 *)draw0 - offsetof(DB, draw));
    db[1].draw.dtd = 1;
    db[0].draw.dtd = 1;
    db[1].disp.isinter = 1;
    db[0].disp.isinter = 1;
    db[1].disp.screen.y = 0x10;
    db[0].disp.screen.y = 0x10;
    db[1].draw.isbg = 0;
    db[0].draw.isbg = 0;
    db[1].ptr = (void *)0x801A8000;
    db[2].ptr = (void *)0x801D0000;
    draw0->r0 = 0;
    draw0->g0 = 0;
    draw0->b0 = 0;
    draw1->r0 = 0;
    draw1->g0 = 0;
    draw1->b0 = 0;
    SetDispMask(1);
    return 0;
}

s32 Boot_ShowScreen2_80136538(void) {
    RECT rect;
    s32 counter;
    s32 flag;

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x280;
    rect.h = 0x100;
    ClearImage2(&rect, 0, 0, 0);
    DrawSync(0);
    rect.x = 0;
    rect.y = 0x100;
    rect.w = 0x280;
    rect.h = 0x100;
    ClearImage2(&rect, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    Load_StartTable_80011104(0, 6);

    counter = -1;
    flag = 1;

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();

        if (flag != 0) {
            if (Load_Poll_800116C0() < 0) {
                flag = 0;
            }
        }

        if (D_800E3950_cd.listIdx != 6) {
            if (counter < 0) {
                counter = 0;
            }
        }

        if (counter >= 0) {
            counter++;
            if (counter >= 0xD3) {
                return 0;
            }
        }

        Cd_Manage_800125B8();
        DrawSync(0);
        VSync(0);
        PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }
}

// Shows image file 0x22 (a TIM list) for 0xF0 frames. Boot_Main calls it unless pad 0
// reads OK as analog (type 7). In game it says the Analog Controller (DUAL SHOCK) is not
// plugged into Controller Port 1 and that the game can only be played with it.
s32 Boot_ShowPadNotice_801366FC(void) {
    RECT rect;
    s32 i;
    Game *ctx;
    u32 dispBase;
    u32 drawBase;
    u32 otBase;

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x280;
    rect.h = 0x100;
    ClearImage2(&rect, 0, 0, 0);
    DrawSync(0);

    rect.x = 0;
    rect.y = 0x100;
    rect.w = 0x280;
    rect.h = 0x100;
    ClearImage2(&rect, 0, 0, 0);
    DrawSync(0);

    VSync(0);
    Cd_ReadFile_800112E4(0x22, 0x80154000);
    Cd_Sync_8001256C(0);
    Tim_LoadList_80068D70((void *)0x80154000);
    DrawSync(0);
    VSync(2);

    i = 0;
    ctx = &D_800EC410_game;
    dispBase = (u32)&ctx->db[0].disp;
    drawBase = (u32)&ctx->db[0].draw;
    otBase = (u32)ctx->db[0].ot;

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();

        if (i >= 0) {
            i++;
            if (i >= 0xF1) {
                return 0;
            }
        }

        Cd_Manage_800125B8();
        DrawSync(0);
        VSync(0);
        PutDispEnv((void *)(ctx->bufIdx * 0x4078 + dispBase));
        PutDrawEnv((void *)(ctx->bufIdx * 0x4078 + drawBase));
        DrawOTag((void *)(ctx->bufIdx * 0x4078 + otBase + 0x3FFC));
    }
}

s32 Boot_RunBoxing_801368A4(void) {
    Bytes8 rect;
    Game *p;
    s32 tmp;

    rect = D_80136B48_boxingClearRect;
    ClearImage((RECT *)&rect, 0, 0, 0);
    DrawSync(0);
    tmp = Minigame_Run_80011A2C(1);
    p = &D_800EC410_game;
    p->gameMode = GAME_MODE_TITLE;
    return tmp * 0;
}

s32 Boot_ReadCheckSectors_80136A50(void) {
    Buf buf;
    Entry entry;
    u8 *p;

    if (D_800E3950_cd.state & 0x10000) {
        Cd_StopXA_8001231C();
        Cd_Flush_80012964(0);
    }

    CdIntToPos(0x18, &buf);
    p = D_800E3950_cd.result;
    entry.name = buf.name;
    entry.dest = D_80136B70_checkSectors;
    entry.count = 2;
    Cd_Queue_80012360(0xE, &D_800E3950_cd.mode, p, 0);
    Cd_Queue_80012360(2, &entry, p, 0);
    Cd_Queue_80012360(1, 0, p, 0);
    Cd_Queue_80012360(0x20, &entry, p, 0);
    Cd_Sync_8001256C(0);
    return 0;
}
