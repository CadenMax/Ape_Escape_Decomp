// fmv_movie.c: the FMV player (game mode 0x1B), 0x801385B0-0x80138EA0, FmvPlayer_Main_801385B0 .. strKickCD_80138E30
// in address order (9 functions). One of the developers' original files, recovered from the link layout: it starts at
// 0x801385B0, 16-aligned right behind the data of the object before it (the VLC table 0x80137AB0-0x801385B0), and its
// own data (the clear rectangle, "\\STR\\SAMPLE.IKI;1", the sample's messages, the load list and the buffer pointers,
// 0x80138EA0-0x80138F80) closes it at the module's end; this linker puts each object's data right behind its code
// (build/tu-map/bns.tsv). It is Sony's movie sample, Psy-Q cd/MOVIE/TUTO0.C ("Movie Sample Program", Run-time Library
// 4.4), adapted: the same functions in the same order (main replaced by the mode handler), the same messages ("file
// not found\n", "time out in strNext()", "time out in strNext() %d\n", "time out in decoding !\n"), its DECENV and
// timeouts (MOVIE_WAIT 2000, WAIT_TIME 0x800000), RGB24 decoding; so the functions keep the sample's names. The
// disassembly carried every function here as data words until 2026-10-24 (docs/hidden-code.md). The file name is
// ours. One setting builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float with gas, pinned for each of its functions
// (tools/compiler_assignments.json; anim alone needs -mhard-float, the others also build without it).
#include "ctx.h"
#include "game.h"
#include "pad.h"

typedef struct {
    s16 x, y, w, h;
} RECT16;

// Sony's DECENV (sample cd/MOVIE/TUTO0.C)
typedef struct {
    u32 *vlcbuf[2];
    s32 vlcid;
    u16 *imgbuf[2];
    s32 imgid;
    RECT16 rect[2];
    s32 rectid;
    RECT16 slice;
    s32 isdone;
} DECENV;

typedef struct {
    u8 minute, second, sector, track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    char name[16];
} CdlFILE;

typedef struct {
    u16 id;
    u16 type;
    u16 secCount;
    u16 nSectors;
    u32 frameCount;
    u32 frameSize;
    u16 width;
    u16 height;
    u32 dummy1;
    u32 dummy2;
    u32 loc;
} StHEADER;

typedef struct {
    RECT16 clip;
    s16 ofs[2];
    RECT16 tw;
    u16 tpage;
    u8 dtd, dfe, isbg, r0, g0, b0;
    u32 dr_env[16];
} DRAWENV;

typedef struct {
    RECT16 disp;
    RECT16 screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0, pad1;
} DISPENV;

extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;
extern RECT16 D_80138EA0_clearRect;
extern char D_80138EA8_fileName[];         // "\\STR\\SAMPLE.IKI;1"
extern char D_80138EBC_notFound[];         // "file not found\n"
extern char D_80138ECC_timeOut[];          // "time out in strNext()"
extern char D_80138EE4_timeOutFrame[];     // "time out in strNext() %d\n"
extern char D_80138F00_timeOutDecode[];    // "time out in decoding !\n"
extern u8 D_80138F20_loadList[];
// The sample's globals under its own names (Ring_Buff, vlc_table, vlcbuf0/1, imgbuf0/1, StrWidth, StrHeight, dec,
// Rewind_Switch); the game keeps the buffers as pointers (to 0x80154000 .. 0x8019FD00, in the module data), not arrays.
extern u32 *D_80138F68_Ring_Buff;
extern u32 *D_80138F6C_vlc_table;
extern u32 *D_80138F70_vlcbuf0;
extern u32 *D_80138F74_vlcbuf1;
extern u16 *D_80138F78_imgbuf0;
extern u16 *D_80138F7C_imgbuf1;
extern s32 D_80138F80_StrWidth;
extern s32 D_80138F84_StrHeight;
extern DECENV D_80138F90_dec;
extern s32 D_80138FC8_Rewind_Switch;
extern s32 D_800B4D5C_StCdIntrFlag;

extern void ResetGraph(s32);
extern void ClearImage(RECT16 *, s32, s32, s32);
extern void DrawSync(s32);
extern s32 VSync(s32);
extern void InitGeom(void);
extern void Gfx_InitBuffers_8005D00C(void);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern s32 CdSearchFile(CdlFILE *, char *);
extern s32 printf(const char *, ...);
extern void DecDCTvlcBuild_80136820(u32 *);
extern s32 CdControlB(s32, u8 *, u8 *);
extern s32 CdControl(s32, u8 *, u8 *);
extern s32 CdRead2(s32);
extern void Pad_Update_80013254(s32);
extern void DecDCTin_80136158(u32 *, s32);
extern void DecDCTout_801361D4(u32 *, s32);
extern void DecDCTReset_80136000(s32);
extern void DecDCToutCallback_80136290(void (*)());
extern s32 StGetBackloc(CdlLOC *);
extern void SetDefDispEnv(DISPENV *, s32, s32, s32, s32);
extern void SetDispMask(s32);
extern void StUnSetRing(void);
extern void StSetRing(u32 *, s32);
extern void StSetStream(s32, s32, s32, void *, void *);
extern void StCdInterrupt(void);
extern s32 StGetNext(u32 **, u32 **);
extern void StFreeRing(u32 *);
extern void LoadImage(RECT16 *, u32 *);
extern void FmvPlayer_DecodeVlc_80137720(u16 *bs, u16 *out);

s32 anim_801386FC(void);
void strSetDefDecEnv_801389CC(DECENV *dec, s32 x0, s32 y0, s32 x1, s32 y1);
void strInit_80138A34(CdlLOC *loc, void (*callback)());
void strCallback_80138AA0(void);
s32 strNextVlc_80138BCC(DECENV *dec);
u32 *strNext_80138C50(DECENV *dec);
void strSync_80138D70(DECENV *dec, s32 mode);
void strKickCD_80138E30(CdlLOC *loc);

// ---- The player --------------------------------------------------------------

// Game mode 0x1B's handler (main's mode table). Clears the screen to black, sets debugText bit 1, plays the movie
// (anim) and then restores the game's display and starts loading D_80138F20_loadList, sets gameMode 3 and runs the
// CD manager until the load is done. This function replaces the sample's main().
s32 FmvPlayer_Main_801385B0(void) {
    RECT16 rect;
    DrawBuffer *p;
    s32 i;

    rect = D_80138EA0_clearRect;
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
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
    D_800EC410_game.bufIdx = 0;
    D_800EC410_game.debugText |= 2;
    InitGeom();
    anim_801386FC();
    VSync(0);
    ClearImage(&rect, 0, 0, 0);
    Gfx_InitBuffers_8005D00C();
    VSync(0);
    PutDispEnv(&D_800EC410_game.db[0].disp);
    PutDrawEnv(&D_800EC410_game.db[0]);
    D_800EC410_game.gameMode = 3;
    Load_StartList_80011194(D_80138F20_loadList);

    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
    }

    return 0;
}

// The sample's anim(), with the game's changes: the file is \\STR\\SAMPLE.IKI;1, a missing file only prints, the
// sound is demuted (CdControlB 0xC) before the first frame and muted (0xB) after the last, each frame polls pad 1
// and any of buttons 0x860 newly pressed ends it, the end frame is 0xECE, VSync(4) per frame, and there is no
// PadStop/ResetGraph/StopCallback epilogue.
s32 anim_801386FC(void) {
    DISPENV disp;
    DRAWENV draw;
    s32 id;
    CdlFILE file;
    CdlLOC save_loc;
    s32 frame_no;

    if (CdSearchFile(&file, D_80138EA8_fileName) == 0) {
        printf(D_80138EBC_notFound);
        return 0;
    }

    strSetDefDecEnv_801389CC(&D_80138F90_dec, 0, 0, 0, 240);
    strInit_80138A34(&file.pos, strCallback_80138AA0);
    DecDCTvlcBuild_80136820(D_80138F6C_vlc_table);

    while (CdControlB(0xC, 0, 0) == 0);

    while (strNextVlc_80138BCC(&D_80138F90_dec) == -1) {
        printf(D_80138ECC_timeOut);
        save_loc = file.pos;
        strKickCD_80138E30(&save_loc);
    }

    D_80138FC8_Rewind_Switch = 0;

    while (1) {
        Pad_Update_80013254(0);
        DecDCTin_80136158(D_80138F90_dec.vlcbuf[D_80138F90_dec.vlcid], 3);
        DecDCTout_801361D4((u32 *)D_80138F90_dec.imgbuf[D_80138F90_dec.imgid],
                           D_80138F90_dec.slice.w * D_80138F90_dec.slice.h / 2);

        while (strNextVlc_80138BCC(&D_80138F90_dec) == -1) {
            frame_no = StGetBackloc(&save_loc);
            printf(D_80138EE4_timeOutFrame, frame_no);
            if (frame_no > 0xECE || frame_no <= 0) {
                save_loc = file.pos;
            }
            strKickCD_80138E30(&save_loc);
        }

        strSync_80138D70(&D_80138F90_dec, 0);
        VSync(4);
        id = D_80138F90_dec.rectid ? 0 : 1;
        SetDefDispEnv(&disp, 0, id * 240, 320 * 3 / 2, 240);
        disp.isrgb24 = 1;
        disp.disp.w = disp.disp.w * 2 / 3;
        PutDispEnv(&disp);
        SetDispMask(1);

        if (D_80138FC8_Rewind_Switch == 1) {
            break;
        }

        if (D_800E53E0_pad.changed & D_800E53E0_pad.held & 0x860) {
            break;
        }
    }

    DecDCToutCallback_80136290(0);
    StUnSetRing();
    while (CdControlB(0xB, 0, 0) == 0);
    while (CdControlB(9, 0, 0) == 0);
    return 0;
}

// The sample's strSetDefDecEnv(): the buffers are pointers in the module's data (D_80138F70..7C).
void strSetDefDecEnv_801389CC(DECENV *dec, s32 x0, s32 y0, s32 x1, s32 y1) {
    dec->vlcbuf[0] = D_80138F70_vlcbuf0;
    dec->vlcbuf[1] = D_80138F74_vlcbuf1;
    dec->vlcid = 0;
    dec->imgbuf[0] = D_80138F78_imgbuf0;
    dec->imgbuf[1] = D_80138F7C_imgbuf1;
    dec->imgid = 0;
    dec->rect[0].x = x0;
    dec->rect[0].y = y0;
    dec->rect[1].x = x1;
    dec->rect[1].y = y1;
    dec->rectid = 0;
    dec->slice.x = x0;
    dec->slice.y = y0;
    dec->slice.w = 16 * 3 / 2;
    dec->isdone = 0;
}

// The sample's strInit(); the stream starts at frame 2 (the sample: START_FRAME 1).
void strInit_80138A34(CdlLOC *loc, void (*callback)()) {
    DecDCTReset_80136000(0);
    DecDCToutCallback_80136290(callback);
    StSetRing(D_80138F68_Ring_Buff, 32);
    StSetStream(1, 2, 0xFFFFFFFF, 0, 0);
    strKickCD_80138E30(loc);
}

// The sample's strCallback() (its RGB24 branch: StCdInterrupt when D_800B4D5C_StCdIntrFlag is set).
void strCallback_80138AA0(void) {
    RECT16 snap_rect;
    s32 id;

    if (D_800B4D5C_StCdIntrFlag) {
        StCdInterrupt();
        D_800B4D5C_StCdIntrFlag = 0;
    }

    id = D_80138F90_dec.imgid;
    snap_rect = D_80138F90_dec.slice;
    D_80138F90_dec.imgid = D_80138F90_dec.imgid ? 0 : 1;
    D_80138F90_dec.slice.x += D_80138F90_dec.slice.w;

    if (D_80138F90_dec.slice.x
        < D_80138F90_dec.rect[D_80138F90_dec.rectid].x + D_80138F90_dec.rect[D_80138F90_dec.rectid].w) {
        DecDCTout_801361D4((u32 *)D_80138F90_dec.imgbuf[D_80138F90_dec.imgid],
                           D_80138F90_dec.slice.w * D_80138F90_dec.slice.h / 2);
    } else {
        D_80138F90_dec.isdone = 1;
        D_80138F90_dec.rectid = D_80138F90_dec.rectid ? 0 : 1;
        D_80138F90_dec.slice.x = D_80138F90_dec.rect[D_80138F90_dec.rectid].x;
        D_80138F90_dec.slice.y = D_80138F90_dec.rect[D_80138F90_dec.rectid].y;
    }

    LoadImage(&snap_rect, (u32 *)D_80138F90_dec.imgbuf[id]);
}

// The sample's strNextVlc(), with the VLC decode done by FmvPlayer_DecodeVlc_80137720 (fmv_vlc.c) instead of
// DecDCTvlc2; like the sample it ends in a bare `return;`.
s32 strNextVlc_80138BCC(DECENV *dec) {
    s32 cnt = 2000;
    u32 *next;

    while ((next = strNext_80138C50(dec)) == 0) {
        if (--cnt == 0) {
            return -1;
        }
    }

    dec->vlcid = dec->vlcid ? 0 : 1;
    FmvPlayer_DecodeVlc_80137720((u16 *)next, (u16 *)dec->vlcbuf[dec->vlcid]);
    StFreeRing(next);
    return;
}

// The sample's strNext(); END_FRAME is 0xECE here.
u32 *strNext_80138C50(DECENV *dec) {
    u32 *addr;
    StHEADER *sector;
    s32 cnt = 2000;

    while (StGetNext(&addr, (u32 **)&sector)) {
        if (--cnt == 0) {
            return 0;
        }
    }

    if (sector->frameCount >= 0xECE) {
        D_80138FC8_Rewind_Switch = 1;
    }

    if (D_80138F80_StrWidth != sector->width || D_80138F84_StrHeight != sector->height) {
        RECT16 rect;

        rect.x = 0;
        rect.y = 0;
        rect.w = 320 * 3 / 2;
        rect.h = 240 * 2;
        ClearImage(&rect, 0, 0, 0);
        D_80138F80_StrWidth = sector->width;
        D_80138F84_StrHeight = sector->height;
    }

    dec->rect[0].w = dec->rect[1].w = D_80138F80_StrWidth * 3 / 2;
    dec->rect[0].h = dec->rect[1].h = D_80138F84_StrHeight;
    dec->slice.h = D_80138F84_StrHeight;
    return addr;
}

// The sample's strSync().
void strSync_80138D70(DECENV *dec, s32 mode) {
    volatile u32 cnt = 0x800000;

    while (dec->isdone == 0) {
        if (--cnt == 0) {
            printf(D_80138F00_timeOutDecode);
            dec->isdone = 1;
            dec->rectid = dec->rectid ? 0 : 1;
            dec->slice.x = dec->rect[dec->rectid].x;
            dec->slice.y = dec->rect[dec->rectid].y;
        }
    }

    dec->isdone = 0;
}

// The sample's strKickCD(): CdlSetloc, CdlSetmode (CdlModeSpeed), VSync(3), CdRead2(Stream2 | Speed | RT).
void strKickCD_80138E30(CdlLOC *loc) {
    u8 param;

    param = 0x80;

loop:
    while (CdControl(2, (u8 *)loc, 0) == 0);
    while (CdControl(0xE, &param, 0) == 0);
    VSync(3);

    if (CdRead2(0x1E0) == 0) {
        goto loop;
    }
}
