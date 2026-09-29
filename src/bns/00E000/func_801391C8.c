#include "ctx.h"
#include "tag24.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 frame;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;

typedef struct {
    u8 unk0[0x158];
    s32 unk158;
    s32 unk15C;
    s32 unk160;
} UnkE53E0;

typedef struct {
    u16 clut;
    u8 u;
    u8 v;
} TexEnt;

extern GfxCtx D_800EC410;
extern UnkE53E0 D_800E53E0;
extern s16 D_8013AF86;
extern s16 D_800E3940[];
extern TexEnt D_8013AFD4[];

extern void Sound_PlaySE_800878D0(s32);
extern s32 func_80138DD8(s32, s32);
extern s32 func_80139588(s32, s32);

#define P ((PolyFT4 *)D_800EC410.prim)

s32 func_801391C8(void) {
    s32 held;

    held = D_800E53E0.unk158;
    D_8013AF86 = 0;
    if (held & 4) {
        D_8013AF86 = 1;
        if (D_800E53E0.unk160 & held & 4) {
            Sound_PlaySE_800878D0(4);
        }
    } else if (held & 8) {
        D_8013AF86 = 2;
        if (D_800E53E0.unk160 & held & 8) {
            Sound_PlaySE_800878D0(4);
        }
    }
    func_80138DD8(1, D_800E3940[3]);
    func_80139588(0x38, 0x48);
    P->len = 9;
    P->code = 0x2D;
    P->clut = D_8013AFD4[D_800E3940[3] + 0xB].clut;
    P->tpage = 0x87;
    P->x0 = 0xF8;
    P->y0 = 0x50;
    P->x1 = 0x138;
    P->y1 = 0x50;
    P->x2 = 0xF8;
    P->y2 = 0x70;
    P->x3 = 0x138;
    P->y3 = 0x70;
    P->u0 = D_8013AFD4[D_800E3940[3] + 0xB].u;
    P->v0 = D_8013AFD4[D_800E3940[3] + 0xB].v;
    P->u1 = D_8013AFD4[D_800E3940[3] + 0xB].u + 0x3F;
    P->v1 = D_8013AFD4[D_800E3940[3] + 0xB].v;
    P->u2 = D_8013AFD4[D_800E3940[3] + 0xB].u;
    P->v2 = D_8013AFD4[D_800E3940[3] + 0xB].v + 0x1F;
    P->u3 = D_8013AFD4[D_800E3940[3] + 0xB].u + 0x3F;
    P->v3 = D_8013AFD4[D_800E3940[3] + 0xB].v + 0x1F;
    {
        Tag *ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)D_800EC410.prim << 8);
        setaddr24(D_800EC410.prim, t);
    }
    D_800EC410.prim += sizeof(PolyFT4);
    return 0;
}
