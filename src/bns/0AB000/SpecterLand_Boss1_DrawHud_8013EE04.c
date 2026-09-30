#include "ctx.h"
#include "inline_n.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag tag;
    u32 rgbc;
    u32 xy;
} Tile1;

typedef struct {
    Tag tag;
    u32 mode;
    u32 rgbc;
    u32 xy;
    u32 uvc;
    u32 wh;
} SprM;

typedef struct {
    Tag tag;
    u32 rgbc;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyFT4;

typedef struct {
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
    u32 c2;
    u32 xy2;
    u32 c3;
    u32 xy3;
} PolyG4;

typedef struct {
    Tag tag;
    u32 mode;
} DrMode;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    u8 pad1A[0x1A];
    s32 unk34;
} StructB;

typedef struct {
    u8 pad0[0x44];
    u8 state;
    u8 unk45;
    s16 timer;
} Boom;

typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
    s16 x;
    s16 y;
} Icon;

typedef struct {
    u8 pad[0x2C];
    u32 sxy;
} Scr;

extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern StructB D_801408C0_bossCtl;
extern s32 D_801408CC;
extern Boom D_80140900_shockwave;
extern Icon D_80140450_hudSprites[];
extern SVECTOR D_801408E4_muzzlePoint;

extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

#define ADDP(q) (((Tag *)(q))->addr = ot[1].addr, ot[1].addr = (u32)(q))

void SpecterLand_Boss1_DrawHud_8013EE04(void) {
    Scr *scr;
    u8 *p;
    Tag *ot;
    Icon *e;
    s32 i;
    s32 k;
    s32 col;
    s16 y;
    u16 sx;

    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    i = D_801408C0_bossCtl.unk0 % 3;
    p = D_800EC410_game.prim;
    scr = (Scr *)0x1F800000;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    for (; i < 0xB8; i += 3) {
        ((Tile1 *)p)->tag.len = 2;
        ((Tile1 *)p)->rgbc = 0x69FFFFFF;
        ((Tile1 *)p)->xy = (i & 0xFFFF) | 0x800000;
        ADDP(p);
        p += sizeof(Tile1);
        ((Tile1 *)p)->tag.len = 2;
        ((Tile1 *)p)->rgbc = 0x69FFFFFF;
        ((Tile1 *)p)->xy = ((0x180 - i) & 0xFFFF) | 0x800000;
        ADDP(p);
        p += sizeof(Tile1);
    }
    for (i = D_801408C0_bossCtl.unk0 % 3; i < 0x78; i += 3) {
        ((Tile1 *)p)->tag.len = 2;
        ((Tile1 *)p)->rgbc = 0x69FFFFFF;
        ((Tile1 *)p)->xy = (i << 16) | 0xC0;
        ADDP(p);
        p += sizeof(Tile1);
        ((Tile1 *)p)->tag.len = 2;
        ((Tile1 *)p)->rgbc = 0x69FFFFFF;
        ((Tile1 *)p)->xy = ((0x100 - i) << 16) | 0xC0;
        ADDP(p);
        p += sizeof(Tile1);
    }
    for (i = 0; i >= 0; i--) {
        if ((D_801408C0_bossCtl.unk4 & 7) < 5) {
            ((SprM *)p)->tag.len = 5;
            ((SprM *)p)->mode = 0xE1000208;
            ((SprM *)p)->rgbc = 0x67000000;
            ((SprM *)p)->xy = (D_80140450_hudSprites[i].y << 16) | (u16)D_80140450_hudSprites[i].x;
            ((SprM *)p)->wh = (D_80140450_hudSprites[i].h << 16) | D_80140450_hudSprites[i].w;
            ((SprM *)p)->uvc = (D_80140450_hudSprites[i].v << 8) | D_80140450_hudSprites[i].u | 0x38770000;
            ADDP(p);
            p += sizeof(SprM);
        }
    }
    ((SprM *)p)->tag.len = 5;
    ((SprM *)p)->mode = 0xE1000208;
    ((SprM *)p)->rgbc = 0x67000000;
    ((SprM *)p)->xy = ((D_801408C0_bossCtl.unk16 - 0x20) << 16) | ((D_801408C0_bossCtl.unk14 - 0x40) & 0xFFFF);
    ((SprM *)p)->wh = 0x100030;
    ((SprM *)p)->uvc = 0x3877A830;
    ADDP(p);
    p += sizeof(SprM);
    if (D_801408C0_bossCtl.unk34 < 0x47C && (D_801408C0_bossCtl.unk0 & 7) < 3) {
        ((PolyFT4 *)p)->tag.len = 9;
        ((PolyFT4 *)p)->rgbc = 0x2E000040;
        ((PolyFT4 *)p)->xy0 = 0x400058;
        ((PolyFT4 *)p)->xy1 = 0x400128;
        ((PolyFT4 *)p)->xy2 = 0xC00058;
        ((PolyFT4 *)p)->xy3 = 0xC00128;
        ((PolyFT4 *)p)->uv0 = 0x3877C000;
        ((PolyFT4 *)p)->uv1 = 0x28C068;
        ((PolyFT4 *)p)->uv2 = 0xD300;
        ((PolyFT4 *)p)->uv3 = 0xD368;
        ADDP(p);
        p += sizeof(PolyFT4);
    }
    col = D_801408CC;
    col = ((0xAA - col * 4) << 16) | ((0x3C - col * 2) << 8) | (col * 6 + 0x28);
    if (D_80140900_shockwave.state == 2) {
        col = D_80140900_shockwave.timer & 0xF;
        if (col >= 8) {
            col = 15 - col;
        }
        col = ((0xAA - col * 8) << 16) | ((0x40 - col * 4) << 8) | (col * 12 + 0x28);
    }
    ((PolyG4 *)p)->tag.len = 8;
    ((PolyG4 *)p)->c0 = 0x3A000000;
    ((PolyG4 *)p)->xy0 = 0;
    ((PolyG4 *)p)->c1 = col;
    ((PolyG4 *)p)->xy1 = 0x180;
    ((PolyG4 *)p)->c2 = col;
    ((PolyG4 *)p)->xy2 = 0x1000000;
    ((PolyG4 *)p)->c3 = 0;
    ((PolyG4 *)p)->xy3 = 0x1000180;
    ADDP(p);
    p += sizeof(PolyG4);
    ((DrMode *)p)->tag.len = 1;
    ((DrMode *)p)->mode = 0xE1000220;
    ADDP(p);
    p += sizeof(DrMode);
    gte_ldv0(&D_801408E4_muzzlePoint);
    gte_rtps();
    gte_stsxy(&scr->sxy);
    y = ((s32)scr->sxy >> 16) - 0x20;
    sx = scr->sxy;
    if (y < 0x92) {
        y = 0x92;
    }
    ((SprM *)p)->tag.len = 5;
    ((SprM *)p)->mode = 0xE1000286;
    ((SprM *)p)->rgbc = 0x65000000;
    ((SprM *)p)->xy = (((s16)y + D_801408C0_bossCtl.unk10 + D_801408C0_bossCtl.unk18) << 16) | (((s16)sx - 0x2E + D_801408C0_bossCtl.unk10 * 4) & 0xFFFF);
    ((SprM *)p)->wh = 0x71005C;
    ((SprM *)p)->uvc = 0x3FE04852;
    ADDP(p);
    p += sizeof(SprM);
    D_800EC410_game.prim = p;
}
