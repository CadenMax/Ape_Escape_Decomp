#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} GRect;

typedef struct {
    GRect clip;
    s16 ofs[2];
    GRect tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u32 dr_env[16];
} DrawEnv;

typedef struct {
    GRect disp;
    GRect screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0, pad1;
} DispEnv;

typedef struct {
    DrawEnv draw;
    DispEnv disp;
    u32 ot[0x1000];
    u8 pad[0x4078 - 0x70 - 0x4000];
} Env;

typedef struct {
    u32 frame;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    Env env[2];
} GfxCtx;

typedef struct {
    u8 unk0[3];
    u8 unk3;
    u8 pad4[0xC];
    u32 unk10;
} Info;

typedef struct {
    u8 r, g, b, cd;
} Col;

extern GfxCtx D_800EC410;
extern Info *D_8013C4F4;
extern s32 D_8013C524;

extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(DispEnv *);
extern void func_80028D50(DrawEnv *);
extern void func_80028CE0(u32 *);
extern void func_801367F0(void);
extern void func_8002B2A0(DrawEnv *, s32, s32, s32, s32);
extern void func_8005DF78(void);
extern void func_801383D4(GRect *, Col *);

void func_80137050(s32 arg0) {
    Col col;
    GRect r;
    s32 n;
    s32 i;

    if ((D_8013C4F4->unk10 >> 3) & 1) {
        n = 0x100;
    } else {
        n = (arg0 != 0) << 8;
    }
    switch (D_8013C4F4->unk3) {
    case 2:
    case 3:
    case 6:
        col.cd = 1;
        break;
    case 1:
    case 4:
    case 5:
        col.cd = 2;
        break;
    case 0:
    case 7:
    case 8:
        n = 1;
        col.cd = 0;
        break;
    }
    func_800286EC(0);
    func_8002E540(D_8013C524);
    i = 0;
    func_80028F1C(&D_800EC410.env[D_800EC410.bufIdx].disp);
    func_80028D50(&D_800EC410.env[D_800EC410.bufIdx].draw);
    func_801367F0();
    func_8002B2A0(&D_800EC410.env[0].draw, i, i, 0x180, 0x100);
    func_8002B2A0(&D_800EC410.env[1].draw, i, 0x100, 0x180, 0x100);
    D_800EC410.env[1].draw.isbg = 0;
    D_800EC410.env[0].draw.isbg = 0;
    func_8005DF78();
    func_800286EC(i);
    for (; i < n; i += 4) {
        col.b = i;
        col.g = i;
        col.r = i;
        func_801383D4(&r, &col);
        func_800286EC(0);
        func_8002E540(D_8013C524);
        func_80028F1C(&D_800EC410.env[D_800EC410.bufIdx].disp);
        func_80028D50(&D_800EC410.env[D_800EC410.bufIdx].draw);
        func_80028CE0(&D_800EC410.env[D_800EC410.bufIdx].ot[0xFFF]);
        if (col.cd == 0) {
            return;
        }
        func_8005DF78();
    }
    D_800EC410.env[1].draw.isbg = 1;
    D_800EC410.env[0].draw.isbg = 1;
}
