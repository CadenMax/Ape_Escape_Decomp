#include "ctx.h"
#include "pad.h"

typedef struct Unk800F5AC0 {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u8 *unk4;
    u8 *unk8;
    u8 padC[4];
    u16 unk10;
    u16 unk12;
    u16 unk14;
} Unk800F5AC0;

extern Unk800F5AC0 D_800F5AC0_msgWin;
extern Pad D_800E53E0_pad;
extern void Text_SetPos_8008DE90(s32 arg0, s32 arg1);
extern u8 *Text_NextGlyph_8008DE48(u8 *arg0, u16 *arg1);
extern void func_8008DAB0(u16 arg0, s32 arg1, s32 arg2);
extern void MsgWin_DrawText_8008E060(void);
extern void Sound_PlaySE_800878D0(s32);

void MsgWin_Step_8008E0DC(void) {
    u16 glyph;
    u8 state;
    s32 btn;
    u8 *p;
    u8 *q;
    u16 old;

    if (D_800F5AC0_msgWin.unk0 == 1 || D_800F5AC0_msgWin.unk0 == 5) {
        return;
    }
    MsgWin_DrawText_8008E060();
    state = D_800F5AC0_msgWin.unk0;
    btn = (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0xEA) != 0;
    if (state == 4) {
        Text_SetPos_8008DE90(0xB8, 0xA0);
        func_8008DAB0(0x104, 0x1F0, 1);
        if (D_800F5AC0_msgWin.unk0 == state && btn) {
            goto skip;
        }
    }
    if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x800) {
    skip:
        D_800F5AC0_msgWin.unk0 = 5;
        D_800F5AC0_msgWin.unk10 = 0x80;
        Sound_PlaySE_800878D0(0);
        return;
    }
    if (D_800F5AC0_msgWin.unk0 == 3) {
        if (!(++D_800F5AC0_msgWin.unk1 & 8)) {
            Text_SetPos_8008DE90(0xB8, 0xA0);
            func_8008DAB0(0x104, 0x1F0, 1);
        }
        if (btn) {
            D_800F5AC0_msgWin.unk0 = 2;
            D_800F5AC0_msgWin.unk8 = ++D_800F5AC0_msgWin.unk4;
            Sound_PlaySE_800878D0(0);
        }
        return;
    }
    goto L;
c0:
    D_800F5AC0_msgWin.unk0 = 4;
    D_800F5AC0_msgWin.unk4 = p - 1;
    return;
cF:
    D_800F5AC0_msgWin.unk0 = 3;
    D_800F5AC0_msgWin.unk4 = p - 1;
    D_800F5AC0_msgWin.unk1 = 0;
    return;
L:
    while (1) {
        q = Text_NextGlyph_8008DE48(D_800F5AC0_msgWin.unk4, &glyph);
        D_800F5AC0_msgWin.unk4 = q;
        old = glyph;
        if (old == 0 || old == 0xF) {
            D_800F5AC0_msgWin.unk4 = q - 1;
            break;
        }
    }
    if (--D_800F5AC0_msgWin.unk12 != 0) {
        return;
    }
    *(volatile u16 *)&D_800F5AC0_msgWin.unk12 = 1;
    p = Text_NextGlyph_8008DE48(*(u8 * volatile *)&D_800F5AC0_msgWin.unk4, &glyph);
    { u16 prev = D_800F5AC0_msgWin.unk14;
    old = glyph;
    D_800F5AC0_msgWin.unk4 = p;
    D_800F5AC0_msgWin.unk14 = glyph;
    if ((u8)glyph < 0x10) {
        if (old == 0) goto c0;
        if (old == 0xF) goto cF;
        if (old == 0xD) {
            if (prev == 0xD) {
                D_800F5AC0_msgWin.unk12 = 0xD;
            }
        }
    } }
}
