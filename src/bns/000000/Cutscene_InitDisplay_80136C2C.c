#include "ctx.h"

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
    u8 unk0[0x1C];
    s32 unk1C;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    s32 unk24;
    s32 unk28;
} Struct800EC060;

typedef struct {
    u8 unk0[0x10];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 rest : 28;
} Info;

typedef struct {
    s16 v[4];
} Q8;

typedef struct {
    s32 y;
    s32 h;
} Marg;

typedef struct {
    u8 pad[0x3C0];
    s16 unk3C0;
    s16 unk3C2;
} Scratch;

extern MYDRAWENV D_800EC420_gameDb;
extern Struct800EC060 D_800EC060_roomGrid;
extern Info *D_8013C4F4_scene;
extern Q8 D_8013C0C0_clearRect;

extern void func_800A3820(void *, s32, s32);
extern void func_8002FB10(s32);
extern void func_8002FAF0(s32, s32);
extern void func_8002B2A0(MYDRAWENV *, s32, s32, s32, s32);
extern void func_8002B360(MYDISPENV *, s32, s32, s32, s32);
extern void func_80031600(s32, s32, s32);
extern void func_80031620(void *);
extern void func_800286EC(s32);

void Cutscene_InitDisplay_80136C2C(void) {
    Marg m;
    Q8 q;
    u8 buf[0x20];
    MYDRAWENV *draw0;
    MYDRAWENV *draw1;
    DB *db;
    u32 bg;
    Scratch *sc = (Scratch *)0x1F800000;

    q = D_8013C0C0_clearRect;
    func_800A3820(buf, 0, 0x20);
    func_8002FB10(0x148);
    func_8002FAF0(0xC0, 0x80);
    if (D_8013C4F4_scene->b3 == 1) {
        m.y = 0x1E;
        m.h = 0x3C;
    } else {
        m.h = 0;
        m.y = 0;
    }
    draw0 = &D_800EC420_gameDb;
    func_8002B2A0(&D_800EC420_gameDb, 0, m.y, 0x180, 0x100 - m.h);
    func_8002B360((MYDISPENV *)((u8 *)draw0 + 0x5C), 0, 0x100, 0x180, 0x100);
    draw1 = (MYDRAWENV *)((u8 *)draw0 + 0x4078);
    db = (DB *)((u8 *)draw0 - 0x10);
    db[0].draw.ofs[1] = 0;
    db[0].draw.ofs[0] = 0;
    func_8002B2A0(draw1, 0, m.y + 0x100, 0x180, 0x100 - m.h);
    func_8002B360((MYDISPENV *)((u8 *)draw1 + 0x5C), 0, 0, 0x180, 0x100);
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
    bg = D_8013C4F4_scene->b2;
    db[1].disp.isinter = 0;
    db[0].disp.isinter = 0;
    draw0->r0 = 0;
    draw0->g0 = 0;
    draw0->b0 = 0;
    draw1->r0 = 0;
    draw1->g0 = 0;
    draw1->b0 = 0;
    D_800EC060_roomGrid.unk23 = 0;
    D_800EC060_roomGrid.unk22 = 0xFF;
    D_800EC060_roomGrid.unk21 = 0xFF;
    D_800EC060_roomGrid.unk20 = 0xFF;
    db[1].draw.isbg = bg;
    db[0].draw.isbg = bg;
    func_80031600(0xFF, 0xFF, 0xFF);
    func_80031620(buf);
    D_800EC060_roomGrid.unk24 = 0;
    D_800EC060_roomGrid.unk28 = 0x2000;
    sc->unk3C0 = D_800EC060_roomGrid.unk24;
    sc->unk3C2 = D_800EC060_roomGrid.unk28;
    D_800EC060_roomGrid.unk1C = 0;
    func_800286EC(0);
}
