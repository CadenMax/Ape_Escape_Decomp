#include "ctx.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u32 uvclut;
    s16 w, h;
} Sprt;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u32 uvclut;
} Sprite;

typedef struct {
    u8 tag[3], len;
    u32 mode;
} Mode;

typedef struct {
    u32 unk0;
    u8 *prim;
    u32 *ot;
    u8 pad[0x8140 - 0xC];
    u8 unk8140;
    u8 pad8141;
    u16 unk8142;
} Gfx;

typedef struct {
    s32 sel;
    s32 unk4;
    s32 unk8;
} Menu;

typedef struct {
    u8 pad[0x158];
    u32 unk158;
    u32 pad15C;
    u32 unk160;
} Pad;

extern Gfx D_800EC410;
extern Menu D_800BF050;
extern Pad D_800E53E0;
extern u32 D_800B2918;
extern u32 D_800B2900[];
extern u8 D_800B2924[];
extern void func_80081FAC(s32, s32, s32, s32);
extern void func_800833FC(s32, s32, s32);
extern u8 *func_800833CC(u8 *, s32);
extern void func_8008231C(u8 *, s32, s32, s32);
extern void func_800821B0(s32, s32, s32);
extern void Text_SetPos_8008DE90(s32, s32);
extern void Text_Print_8008DEA8(u8 *);
extern void Sound_PlaySE_800878D0(s32);
extern s32 func_80087D3C(s32);
extern s32 Sound_SetVolume_800863BC(s32, s32);
extern void func_80086500(s32);
extern void func_8008658C(void *);
extern void func_80081DE8(void);

/* Pause OPTIONS page (Vibration, Sound Stereo/Mono, Music, SFX, Default
 * Settings). Returns -1 when the player backs out. */
s32 Pause_OptionsScreen_80082E3C(void) {
    s32 sel = D_800BF050.sel;
    u32 *ot = D_800EC410.ot;
    u8 *p;
    u32 t;
    s32 i;
    u32 btn;
    s32 v;
    u8 *tbl;
    s32 t2;

    func_80081FAC(0x1E, 0x1E, 0x130, 0xB0);
    p = D_800EC410.prim;
    ((Sprt *)p)->len = 4;
    ((Sprt *)p)->code = 0x65;
    t = (D_800EC410.unk0 >> 2) % 3;
    if (sel < 5) {
        ((Sprt *)p)->x = 0x1C;
        ((Sprt *)p)->y = sel * 26 - (t - 0x1C);
    } else {
        ((Sprt *)p)->x = 0xDC;
        ((Sprt *)p)->y = 0x9E - t;
    }
    ((Sprt *)p)->uvclut = D_800B2918;
    ((Sprt *)p)->w = 0x20;
    ((Sprt *)p)->h = 0x20;
    addPrim24(ot, p);
    p += 0x14;
    for (i = 0; i < 5; i++) {
        ((Sprite *)p)->len = 3;
        ((Sprite *)p)->code = 0x7D;
        ((Sprite *)p)->x = 0x34;
        ((Sprite *)p)->y = 0x34 + i * 26;
        ((Sprite *)p)->uvclut = D_800B2900[i];
        addPrim24(ot, p);
        p += 0x10;
    }
    D_800EC410.prim = p;
    func_800833FC(0xA8, 0x68, D_800BF050.unk8);
    func_800833FC(0xA8, 0x82, D_800BF050.unk4);
    p = D_800EC410.prim;
    ((Mode *)p)->len = 1;
    ((Mode *)p)->mode = 0xE100023A;
    addPrim24(ot, p);
    p += 8;
    D_800EC410.prim = p;
    for (i = 0; i < 5; i++) {
        func_8008231C(func_800833CC(D_800B2924, i), 0x54, 0x34 + i * 26, 2);
    }
    tbl = D_800B2924;
    func_8008231C(func_800833CC(tbl, 5), 0xB8, 0x34, 1);
    func_8008231C(func_800833CC(tbl, 6), 0xF4, 0x34, 1);
    func_800821B0(D_800EC410.unk8140 ? 0xC8 : 0x104, 0x34, 0x40);
    func_8008231C(func_800833CC(tbl, 7), 0xB4, 0x4E, 1);
    func_8008231C(func_800833CC(tbl, 8), 0x104, 0x4E, 1);
    func_800821B0(D_800EC410.unk8142 ? 0xD4 : 0x124, 0x4E, 0x58);
    func_8008231C(func_800833CC(tbl, 9), 0x104, 0xB6, 0);
    Text_SetPos_8008DE90(0xE4, 0xB6);
    Text_Print_8008DEA8(func_800833CC(tbl, 0xB));
    btn = D_800E53E0.unk158 & D_800E53E0.unk160;
    switch (sel) {
    case 0:
        if (btn & 0xA0F0) {
            D_800EC410.unk8140 ^= 1;
            Sound_PlaySE_800878D0(3);
        }
        break;
    case 1:
        if (btn & 0xA0F0) {
            D_800EC410.unk8142 ^= 1;
            func_80087D3C(D_800EC410.unk8142);
            Sound_PlaySE_800878D0(3);
        }
        break;
    case 2:
        v = D_800BF050.unk8;
        if (btn & 0x2000) {
            v += 8;
        }
        if (btn & 0x8000) {
            v -= 8;
        }
        if (btn & 0xA000) {
            Sound_PlaySE_800878D0(0x10);
        }
        if (v >= 0) {
            if (v < 0x80) {
                t2 = v;
            } else {
                t2 = 0x7F;
            }
        } else {
            t2 = 0;
        }
        v = t2;
        D_800BF050.unk8 = v;
        Sound_SetVolume_800863BC(D_800BF050.unk4, v);
        break;
    case 3:
        v = D_800BF050.unk4;
        if (btn & 0x2000) {
            v += 8;
        }
        if (btn & 0x8000) {
            v -= 8;
        }
        if (btn & 0xA000) {
            Sound_PlaySE_800878D0(0x10);
        }
        if (v >= 0) {
            if (v < 0x80) {
                t2 = v;
            } else {
                t2 = 0x7F;
            }
        } else {
            t2 = 0;
        }
        v = t2;
        D_800BF050.unk4 = v;
        Sound_SetVolume_800863BC(v, D_800BF050.unk8);
        break;
    case 4:
        if (btn & 0xF0) {
            func_80086500(1);
            func_8008658C(&D_800BF050.unk4);
            D_800EC410.unk8140 = 1;
            D_800EC410.unk8142 = 1;
            func_80087D3C(1);
            Sound_PlaySE_800878D0(3);
        }
        break;
    }
    if (btn & 0x1000) {
        sel--;
        Sound_PlaySE_800878D0(0);
    }
    if (btn & 0x4000) {
        Sound_PlaySE_800878D0(0);
        sel++;
    }
    sel = (sel + 5) % 5;
    if (btn & 0x800) {
        Sound_PlaySE_800878D0(1);
        return -1;
    }
    D_800BF050.sel = sel;
    func_80081DE8();
    return 0;
}
