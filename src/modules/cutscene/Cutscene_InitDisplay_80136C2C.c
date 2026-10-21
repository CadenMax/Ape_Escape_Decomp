#include "ctx.h"
#include "cutscene.h"
#include "roomgrid.h"

typedef struct {
    s16 x, y;
    s16 w, h;
} GRECT;

typedef struct {
    GRECT clip;
    s16 ofs[2];
    GRECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u32 dr_env[16];
} MYDRAWENV;

typedef struct {
    GRECT disp;
    GRECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0, pad1;
} MYDISPENV;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    void *ptr;
    MYDRAWENV draw;
    MYDISPENV disp;
    u32 buf[0xFFE];
} DB;

typedef struct {
    s16 v[4];
} Q8;

typedef struct {
    s32 y;
    s32 h;
} Marg;

typedef struct {
    u8 pad[0x3C0];
    s16 fogScale;                       // scratchpad draw block +0x3C0
    s16 fogStart;                       // scratchpad draw block +0x3C2
} Scratch;

extern MYDRAWENV D_800EC420_gameDb;
extern Scene *D_8013C4F4_scene;
extern Q8 D_8013C0C0_doubleBufferRect;

extern void memset(void *, s32, s32);
extern void SetGeomScreen(s32);
extern void SetGeomOffset(s32, s32);
extern void SetDefDrawEnv(MYDRAWENV *, s32, s32, s32, s32);
extern void SetDefDispEnv(MYDISPENV *, s32, s32, s32, s32);
extern void SetBackColor(s32, s32, s32);
extern void SetColorMatrix(void *);
extern void DrawSync(s32);

void Cutscene_InitDisplay_80136C2C(void) {
    Marg m;
    Q8 q;
    u8 buf[0x20];
    MYDRAWENV *draw0;
    MYDRAWENV *draw1;
    DB *db;
    u32 bg;
    Scratch *sc = (Scratch *)0x1F800000;

    q = D_8013C0C0_doubleBufferRect; // copied, never used; the original performs the copy, needed for the byte match
    memset(buf, 0, 0x20);
    SetGeomScreen(0x148);
    SetGeomOffset(0xC0, 0x80);

    if (D_8013C4F4_scene->hdr.flags.b.letterbox == 1) {
        m.y = 0x1E;
        m.h = 0x3C;
    } else {
        m.h = 0;
        m.y = 0;
    }

    draw0 = &D_800EC420_gameDb;
    SetDefDrawEnv(&D_800EC420_gameDb, 0, m.y, 0x180, 0x100 - m.h);
    SetDefDispEnv((MYDISPENV *)((u8 *)draw0 + 0x5C), 0, 0x100, 0x180, 0x100);
    draw1 = (MYDRAWENV *)((u8 *)draw0 + 0x4078);
    db = (DB *)((u8 *)draw0 - 0x10);
    db[0].draw.ofs[1] = 0;
    db[0].draw.ofs[0] = 0;
    SetDefDrawEnv(draw1, 0, m.y + 0x100, 0x180, 0x100 - m.h);
    SetDefDispEnv((MYDISPENV *)((u8 *)draw1 + 0x5C), 0, 0, 0x180, 0x100);
    db[1].disp.screen.y = 0x14;
    db[0].disp.screen.y = 0x14;
    db[1].draw.ofs[0] = 0;
    db[1].draw.ofs[1] = 0x100;
    db[1].disp.screen.h = 0x100;
    db[0].disp.screen.h = 0x100;
    db[1].ptr = (void *)0x801C6000;
    db[2].ptr = (void *)0x801DF000;
    db[1].draw.dtd = 1;
    db[0].draw.dtd = 1;
    db[1].draw.dfe = 0;
    db[0].draw.dfe = 0;
    bg = D_8013C4F4_scene->hdr.flags.b.isbg;
    db[1].disp.isinter = 0;
    db[0].disp.isinter = 0;
    draw0->r0 = 0;
    draw0->g0 = 0;
    draw0->b0 = 0;
    draw1->r0 = 0;
    draw1->g0 = 0;
    draw1->b0 = 0;
    D_800EC060_roomGrid.backColour.pad = 0;
    D_800EC060_roomGrid.backColour.b = 0xFF;
    D_800EC060_roomGrid.backColour.g = 0xFF;
    D_800EC060_roomGrid.backColour.r = 0xFF;
    db[1].draw.isbg = bg;
    db[0].draw.isbg = bg;
    SetBackColor(0xFF, 0xFF, 0xFF);
    SetColorMatrix(buf);
    D_800EC060_roomGrid.fogScale = 0;
    D_800EC060_roomGrid.fogStart = 0x2000;
    sc->fogScale = D_800EC060_roomGrid.fogScale;
    sc->fogStart = D_800EC060_roomGrid.fogStart;
    *(s32 *)&D_800EC060_roomGrid.fogColour = 0;
    DrawSync(0);
}
