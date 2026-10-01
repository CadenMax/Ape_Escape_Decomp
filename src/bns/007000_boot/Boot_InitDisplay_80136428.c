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

extern MYDRAWENV D_800EC420_gameDb;

extern void func_8002FAF0(s32, s32);
extern void func_8002B2A0(MYDRAWENV *, s32, s32, s32, s32);
extern void func_8002B360(MYDISPENV *, s32, s32, s32, s32);
extern void func_80028654(s32);

s32 Boot_InitDisplay_80136428(void) {
    MYDRAWENV *draw0;
    MYDRAWENV *draw1;
    DB *db;

    func_8002FAF0(0xC0, 0x80);

    draw0 = &D_800EC420_gameDb;
    func_8002B2A0(draw0, 0, 0, 0x280, 0x200);
    draw1 = (MYDRAWENV *)((u8 *)draw0 + 0x4078);
    func_8002B2A0(draw1, 0, 0, 0x280, 0x200);
    func_8002B360((MYDISPENV *)((u8 *)draw0 + 0x5C), 0, 0, 0x280, 0x200);
    func_8002B360((MYDISPENV *)((u8 *)draw1 + 0x5C), 0, 0, 0x280, 0x200);

    db = (DB *)((u8 *)draw0 - 0x10);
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
    func_80028654(1);
    return 0;
}
