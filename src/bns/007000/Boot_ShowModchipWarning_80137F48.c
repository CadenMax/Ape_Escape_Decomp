#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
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
} DRAWENV;

typedef struct {
    GRECT disp;
    GRECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0, pad1;
} DISPENV;

extern u32 D_801384A0_glyphColor;
extern u8 T_801383D0[];

extern void func_80028370(s32);
extern void func_8002E844(void);
extern void func_8002B2A0(DRAWENV *, s32, s32, s32, s32);
extern void func_8002B360(DISPENV *, s32, s32, s32, s32);
extern s32 func_8002EE24(void);
extern void func_80028D50(DRAWENV *);
extern void func_80028F1C(DISPENV *);
extern void func_80028C84(u32 *);
extern void Boot_DrawKanjiText_80138090(u8 *, GRECT *);
extern void Boot_DrawNoEntrySign_80138244(void);
extern void func_80028654(s32);
extern void func_800A37E0(void);

// No static caller (see Boot_CdRawCommand); ends in exit().
void Boot_ShowModchipWarning_80137F48(void) {
    DRAWENV draw;
    DISPENV disp;
    u32 prim[3];
    GRECT r;
    s32 i;

    func_80028370(3);
    func_8002E844();
    func_80028370(0);
    func_8002B2A0(&draw, 0, 0, 0x140, 0xF0);
    func_8002B360(&disp, 0, 0, 0x140, 0xF0);
    {
        s32 m = func_8002EE24();
        s32 one = 1;
        if (m == one) {
            disp.screen.y = 0x11;
        }
        draw.isbg = one;
    }
    draw.r0 = 0;
    draw.g0 = 0;
    draw.b0 = 0;
    func_80028D50(&draw);
    func_80028F1C(&disp);
    prim[0] = 0x2000000;
    prim[1] = 0xE6000002;
    prim[2] = 0;
    func_80028C84(prim);
    D_801384A0_glyphColor = 0xFFFF;
    for (i = 0; i < 2; i++) {
        r.x = i + 0x50;
        r.h = 0xF;
        r.w = 0x10;
        r.y = i + 0x5C;
        Boot_DrawKanjiText_80138090(T_801383D0, &r);
        D_801384A0_glyphColor = 0x8000;
    }
    Boot_DrawNoEntrySign_80138244();
    func_80028654(1);
    func_800A37E0();
}
