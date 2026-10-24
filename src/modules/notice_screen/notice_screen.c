// notice_screen.c: the notice screens of modes 0x1F/0x20, 0x80136000-0x80136CE0, NoticeScreen_MainNotice_80136000
// .. NoticeScreen_DrawGlyphText_80136BF8 in address order (7 functions). One of the developers' original files,
// recovered from the link layout: it opens the module, at its load address; it runs to the end of the module's
// code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 1 of its
// function starts could begin an object unseen (16-aligned, no padding before it); it shows nothing either way, so
// it is one file as far as the layout shows. The file name is ours: no string in the module names a source file.
// One setting builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float with gas, pinned for each of its functions
// (tools/compiler_assignments.json).
#include "ctx.h"
#include "game.h"
#include "pad.h"
#include "tag24.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Mode;

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0, w, h;
} Tile;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
} Sprt8;

extern u8 D_80136CF8_noticeLoadList[];
extern s16 D_80136CF0_page;
extern s16 D_801391BA;
extern s16 D_80136CF4_fadeLevel;
extern Pad D_800E53E0_pad;
extern Game D_800EC410_game;
extern Unk8 D_80136CE0_clearRect;
extern s16 D_8013AF7E;
extern s16 D_80136CF2_fadeState;
extern s16 D_8013AF90;
extern u8 *D_800EC414_gamePrim;
extern char D_80136D18_noticeWords[][0x20];
extern u8 D_80136D08_pictureLoadList[];
extern u8 D_80136E98_glyphWidths[];

extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void func_80136CC4(void);
extern s32 func_80137470(void);
extern void Sound_PlaySE_800878D0(s32);
extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void func_8014019C(void);
extern s32 func_80139F20(void);
extern void func_80139A54(s32);
extern void func_80139A80(void);
extern void DrawSync(s32);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void ClearImage(void *, s32, s32, s32);
extern void Text_SetPos_8008DE90(s16, s16);
extern void Text_Print_8008DEA8(char *);
extern s32 Text_Width_8008DEFC(char *);
extern void SetDrawTPage(u8 *, s32, s32, s32);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

static inline void addp2(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

s32 NoticeScreen_DrawNoticePages_801362B8(void);
s32 NoticeScreen_DrawPicture_8013690C(void);
s32 NoticeScreen_UpdateFade_80136A28(void);
s32 NoticeScreen_DrawFade_80136B00(void);

s32 NoticeScreen_MainNotice_80136000(void) {
    Unk8 rect;
    s16 var_s2;
    s32 temp;
    s32 idx;
    s32 i;
    DrawBuffer *p;

    rect = D_80136CE0_clearRect;
    Load_StartList_80011194(D_80136CF8_noticeLoadList);

    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
        VSync(2);
    }

    DrawSync(0);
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
    p->draw.b0 = 0;
    i = 1;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0;

    D_800EC410_game.bufIdx = 0;
    D_800EC410_game.debugText |= 2;
    D_80136CF2_fadeState = 0;
    D_80136CF4_fadeLevel = 0x1E;

    while (1) {
        Pad_Update_80013254(2);
        Gfx_SwapBuffers_8005DF78();

        if (NoticeScreen_UpdateFade_80136A28() < 0) {
            if (D_80136CF0_page == 1) {
                break;
            }

            D_80136CF0_page = 1;
            D_80136CF2_fadeState = 0;
            D_80136CF4_fadeLevel = 0x1E;
        }

        if (D_80136CF2_fadeState == 1 && (D_800E53E0_pad.changed & D_800E53E0_pad.held & 0x860)) {
            Sound_PlaySE_800878D0(2);
            D_80136CF2_fadeState = 2;
            D_80136CF4_fadeLevel = 0;
        }

        NoticeScreen_DrawNoticePages_801362B8();
        DrawSync(0);
        VSync(2);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        PutDispEnv(&D_800EC410_game.db[idx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }

    D_800EC410_game.gameMode = 0xD;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    return 0;
}

s32 NoticeScreen_DrawNoticePages_801362B8(void) {
    Sprt *t;
    s32 x;

    t = (Sprt *)D_800EC410_game.prim;

    if (D_80136CF0_page == 0) {
        x = 0x28;
        Text_SetPos_8008DE90(x, 0x46);
        Text_Print_8008DEA8(D_80136D18_noticeWords[0]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[0]) + 8;
        Text_SetPos_8008DE90(x, 0x46);
        Text_Print_8008DEA8(D_80136D18_noticeWords[1]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[1]) + 8;
        Text_SetPos_8008DE90(x, 0x46);
        Text_Print_8008DEA8(D_80136D18_noticeWords[2]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[2]) + 8;
        Text_SetPos_8008DE90(x, 0x46);
        Text_Print_8008DEA8(D_80136D18_noticeWords[3]);
        x = 0x28;
        Text_SetPos_8008DE90(x, 0x5A);
        Text_Print_8008DEA8(D_80136D18_noticeWords[4]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[4]) + 8;
        Text_SetPos_8008DE90(x, 0x5A);
        Text_Print_8008DEA8(D_80136D18_noticeWords[5]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[5]) + 8;
        Text_SetPos_8008DE90(x, 0x5A);
        Text_Print_8008DEA8(D_80136D18_noticeWords[6]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[6]) + 8;
        Text_SetPos_8008DE90(x, 0x5A);
        Text_Print_8008DEA8(D_80136D18_noticeWords[7]);
        x = 0x28;
        Text_SetPos_8008DE90(x, 0x6E);
        Text_Print_8008DEA8(D_80136D18_noticeWords[8]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[8]) + 8;
        Text_SetPos_8008DE90(x, 0x6E);
        Text_Print_8008DEA8(D_80136D18_noticeWords[9]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[9]) + 8;
        Text_SetPos_8008DE90(x, 0x6E);
        Text_Print_8008DEA8(D_80136D18_noticeWords[10]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[10]) + 12;
        Text_SetPos_8008DE90(x, 0x6E);
        Text_Print_8008DEA8(D_80136D18_noticeWords[11]);
        t = (Sprt *)D_800EC410_game.prim;
        *(u32 *)&t->r = 0x808080;
        t->len = 4;
        t->code = 0x64;
        t->x = 0xC0;
        t->y = 0x80;
        t->w = 0xC0;
        t->h = 0x80;
        t->clut = 0x3FD8;
        t->u = 0;
        t->v = 0;
        addp2(D_800EC410_game.ot, t);
        t++;
        ((Mode *)t)->len = 1;
        ((Mode *)t)->code = 0xE1000286;
        addp2(D_800EC410_game.ot, t);
        t = (Sprt *)((u8 *)t + 8);
    } else {
        *(u32 *)&t->r = 0x808080;
        t->len = 4;
        t->code = 0x64;
        t->x = 0x20;
        t->y = 0x10;
        t->w = 0xFF;
        t->h = 0xF0;
        t->clut = 0x3F98;
        t->u = 0;
        t->v = 0;
        addp(D_800EC410_game.ot, t);
        t++;
        ((Mode *)t)->len = 1;
        ((Mode *)t)->code = 0xE1000288;
        addp(D_800EC410_game.ot, t);
        t = (Sprt *)((u8 *)t + 8);
        *(u32 *)&t->r = 0x808080;
        t->len = 4;
        t->code = 0x64;
        t->x = 0x11F;
        t->y = 0x10;
        t->w = 0x40;
        t->h = 0xF0;
        t->clut = 0x3F98;
        t->u = 0;
        t->v = 0;
        addp(D_800EC410_game.ot, t);
        t++;
        ((Mode *)t)->len = 1;
        ((Mode *)t)->code = 0xE100028A;
        addp(D_800EC410_game.ot, t);
        t = (Sprt *)((u8 *)t + 8);
    }

    D_800EC414_gamePrim = (u8 *)t;
    return 0;
}

s32 NoticeScreen_MainPicture_8013668C(void) {
    Unk8 rect;
    s16 var_s2;
    s32 temp;
    s32 idx;
    s32 i;
    DrawBuffer *p;

    rect = D_80136CE0_clearRect;
    Load_StartList_80011194(D_80136D08_pictureLoadList);

    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
        VSync(2);
    }

    DrawSync(0);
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
    p->draw.b0 = 0;
    i = 1;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0;

    D_800EC410_game.bufIdx = 0;
    D_800EC410_game.debugText |= 2;
    D_80136CF2_fadeState = 0;
    D_80136CF4_fadeLevel = 0x1E;

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();

        if (NoticeScreen_UpdateFade_80136A28() < 0) {
            break;
        }

        if (D_80136CF2_fadeState == 1 && (D_800E53E0_pad.changed & D_800E53E0_pad.held & 0x860)) {
            Sound_PlaySE_800878D0(2);
            D_80136CF2_fadeState = 2;
            D_80136CF4_fadeLevel = 0;
        }

        NoticeScreen_DrawPicture_8013690C();
        DrawSync(0);
        VSync(2);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        PutDispEnv(&D_800EC410_game.db[idx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }

    D_800EC410_game.gameMode = 3;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    return 0;
}

s32 NoticeScreen_DrawPicture_8013690C(void) {
    Sprt *t;

    t = (Sprt *)D_800EC410_game.prim;
    *(u32 *)&t->r = 0x808080;
    t->len = 4;
    t->code = 0x64;
    t->x = 0;
    t->y = 0x10;
    t->w = 0xFF;
    t->h = 0xF0;
    t->clut = 0;
    t->u = 0;
    t->v = 0;
    addp(D_800EC410_game.ot, t);
    t++;
    ((Mode *)t)->len = 1;
    ((Mode *)t)->code = 0xE1000306;
    addp(D_800EC410_game.ot, t);
    t = (Sprt *)((u8 *)t + 8);
    *(u32 *)&t->r = 0x808080;
    t->len = 4;
    t->code = 0x64;
    t->x = 0xFF;
    t->y = 0x10;
    t->w = 0xC0;
    t->h = 0xF0;
    t->clut = 0;
    t->u = 0;
    t->v = 0;
    addp(D_800EC410_game.ot, t);
    t++;
    ((Mode *)t)->len = 1;
    ((Mode *)t)->code = 0xE100030A;
    addp(D_800EC410_game.ot, t);
    t = (Sprt *)((u8 *)t + 8);
    D_800EC410_game.prim = (u8 *)t;
    return 0;
}

s32 NoticeScreen_UpdateFade_80136A28(void) {
    switch (D_80136CF2_fadeState) {
    case 0:
        NoticeScreen_DrawFade_80136B00();
        D_80136CF4_fadeLevel--;
        if (D_80136CF4_fadeLevel < 0) {
            D_80136CF2_fadeState = 1;
            D_80136CF4_fadeLevel = 0;
        }
        break;
    case 1:
        break;
    case 2:
        NoticeScreen_DrawFade_80136B00();
        D_80136CF4_fadeLevel++;
        if (D_80136CF4_fadeLevel >= 0x1F) {
            D_80136CF2_fadeState = 1;
            D_80136CF4_fadeLevel = 0;
            return -1;
        }
        break;
    }

    return 0;
}

s32 NoticeScreen_DrawFade_80136B00(void) {
    u8 *prim = D_800EC410_game.prim;
    s32 c = D_80136CF4_fadeLevel * 255 / 30;

    ((Tile *)prim)->len = 3;
    ((Tile *)prim)->code = 0x62;
    ((Tile *)prim)->w = 0x180;
    ((Tile *)prim)->x0 = 0;
    ((Tile *)prim)->y0 = 0;
    ((Tile *)prim)->h = 0x100;
    ((Tile *)prim)->r0 = ((Tile *)prim)->g0 = ((Tile *)prim)->b0 = c;
    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)prim << 8);
        setaddr24(prim, t);
    }

    prim += 0x10;
    ((Mode *)prim)->len = 1;
    ((Mode *)prim)->code = 0xE1000240;
    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)prim << 8);
        setaddr24(prim, t);
    }

    prim += 8;
    D_800EC410_game.prim = prim;
    return 0;
}

// Not called anywhere in the module.
void NoticeScreen_DrawGlyphText_80136BF8(u8 *str, s32 x, s32 y, s32 clutY) {
    u8 *prim = D_800EC410_game.prim;
    Tag *ot = (Tag *)D_800EC410_game.ot;
    Sprt8 *sprt;
    u8 c;

    for (c = *str; c != 0; c = *str) {
        sprt = (Sprt8 *)prim;
        sprt->len = 3;
        sprt->code = 0x7D;
        sprt->x0 = x;
        sprt->y0 = y;
        sprt->u0 = (c & 0xF) << 4;
        sprt->v0 = c & 0xF0;
        sprt->clut = ((clutY + 0x100) << 6) | 0x1B;
        addPrim24(ot, prim);
        prim += 0x10;
        str++;
        x += D_80136E98_glyphWidths[c];
    }

    SetDrawTPage(prim, 0, 1, 0x16);
    addPrim24(ot, prim);
    prim += 8;
    D_800EC410_game.prim = prim;
}
