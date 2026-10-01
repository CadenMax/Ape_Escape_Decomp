#include "ctx.h"

typedef struct {
    s32 unk0; // 0x00
    u8 r0;                              // SPRT r0
    u8 g0;                              // SPRT g0
    u8 b0;                              // SPRT b0
    u8 unk7; // 0x07
    s16 x0;                             // SPRT x0
    s16 y0;                             // SPRT y0
    u8 u0;                              // SPRT u0
    u8 v0;                              // SPRT v0
    s16 clut;                           // SPRT clut
    s16 w;                              // SPRT w
    s16 h;                              // SPRT h
} SubA;

typedef struct {
    SubA buf0;                          // sprite for buffer 0
    SubA buf1;                          // sprite for buffer 1 (copy of buf0)
} StructA;

typedef struct {
    s32 unk0; // 0x00
    s32 unk4; // 0x04
    s32 unk8; // 0x08
} SubB;

typedef struct {
    SubB buf0;                          // DR_MODE for buffer 0
    SubB buf1;                          // DR_MODE for buffer 1 (copy of buf0)
} StructB;

typedef struct {
    u16 x;                              // screen x
    u16 y;                              // screen y
    u16 w;                              // width
    u16 h;                              // height
    u16 u;                              // texture u
    u16 v;                              // texture v
    s16 tpage;                          // texture page, for SetDrawMode
    u16 clut;                           // CLUT
} Entry;

extern s16 D_8015DA08_messageTimers[];
extern s16 D_80144E60_messageX[];
extern s16 D_80144E70_messageY[];
extern u8 *D_80155920_messageText[];
extern Entry D_8013832C_bannerTable[];
extern StructA D_80141D30_bannerSprites;
extern StructB D_80140518_bannerDrawMode;

extern s16 D_801558C0_messagePrio[];
extern u8 D_80137F24_propGlyphs[];
extern u8 D_80138024_propGlyphsExt[];
extern void func_80128098(StructA *);
extern void func_80127FD8(StructA *, s32);
extern void func_80128008(StructA *, s32);
extern void func_80128148(StructB *, s32, s32, s32, s32);

void Ski_ShowMessage_80101A6C(s16 slot, u8 *msg, s16 time, s16 prio) {
    Entry *e;
    u16 t0;
    u16 t2;
    u16 t4;
    u16 t6;
    u16 t8;
    u16 tA;
    u16 tE;
    s16 i;
    s16 w;
    s16 flag;
    u8 c;

    if (slot >= 8) {
        return;
    }
    for (; slot < 8; slot += 2) {
        if (D_8015DA08_messageTimers[slot] == 0) {
            break;
        }
        if (prio != 0 && D_801558C0_messagePrio[slot] == prio) {
            break;
        }
    }
    if (slot >= 8) {
        return;
    }
    if (time == 0) {
        for (; slot < 6; slot += 2) {
            D_8015DA08_messageTimers[slot] = D_8015DA08_messageTimers[slot + 2];
            D_80144E60_messageX[slot] = D_80144E60_messageX[slot + 2];
            D_80144E70_messageY[slot] = D_80144E70_messageY[slot + 2];
            D_80155920_messageText[slot] = D_80155920_messageText[slot + 2];
        }
        D_8015DA08_messageTimers[slot] = 0;
        return;
    }
    if (msg[0] == 0x1F) {
        e = &D_8013832C_bannerTable[msg[1]];
        D_80144E60_messageX[slot] = e->x;
        D_80144E70_messageY[slot] = e->y;
        if (slot == 0) {
            t0 = e->x;
            t2 = e->y;
            t4 = e->w;
            t6 = e->h;
            t8 = e->u;
            tA = e->v;
            tE = e->clut;

            func_80128098(&D_80141D30_bannerSprites);
            func_80127FD8(&D_80141D30_bannerSprites, 0);
            func_80128008(&D_80141D30_bannerSprites, 1);

            D_80141D30_bannerSprites.buf0.r0 = 0x80;
            D_80141D30_bannerSprites.buf0.g0 = 0x80;
            D_80141D30_bannerSprites.buf0.b0 = 0x80;
            D_80141D30_bannerSprites.buf0.x0 = t0;
            D_80141D30_bannerSprites.buf0.y0 = t2;
            D_80141D30_bannerSprites.buf0.w = t4;
            D_80141D30_bannerSprites.buf0.h = t6;
            D_80141D30_bannerSprites.buf0.u0 = t8;
            D_80141D30_bannerSprites.buf0.v0 = tA;
            D_80141D30_bannerSprites.buf0.clut = tE;

            func_80128148(&D_80140518_bannerDrawMode, 0, 0, e->tpage, 0);

            D_80141D30_bannerSprites.buf1 = D_80141D30_bannerSprites.buf0;
            D_80140518_bannerDrawMode.buf1 = D_80140518_bannerDrawMode.buf0;
        }
    } else {
        flag = 0;
        i = w = flag;
        if (msg[0] != 0) {
            do {
                c = msg[i];
                if (c >= 0x20) {
                    if (flag != 0) {
                        if (c < 0x30) {
                            w += 12;
                        } else if (c < 0x60) {
                            { s32 k = D_80137F24_propGlyphs[((msg[i] - 0x20) * 4) | 2]; w += 2; w += k; }
                        } else {
                            w += 2;
                            w += (s8)D_80138024_propGlyphsExt[(msg[i] - 0x60) * 8] + D_80138024_propGlyphsExt[(msg[i] - 0x60) * 8 + 4];
                        }
                    } else {
                        w += 8;
                    }
                }
                if (msg[i] == 0x18) {
                    flag ^= 1;
                }
                i++;
            } while (msg[i] != 0);
        }
        D_80144E60_messageX[slot] = 0xA0 - w / 2;
        D_80144E70_messageY[slot] = 0x70 - flag * 4;
    }
    D_80155920_messageText[slot] = msg;
    D_801558C0_messagePrio[slot] = prio;
    D_8015DA08_messageTimers[slot] = time;
}
