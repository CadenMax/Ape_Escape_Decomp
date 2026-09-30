#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    u32 xy;
    u8 u, v;
    u16 clut;
    u32 wh;
} Prim;

typedef struct {
    u8 pad0[0x1C];
    s16 unk1C;
    u8 pad1E[0x5E - 0x1E];
    char unk5E[0xC];
    char unk6A[0x88 - 0x6A];
} Rec;

typedef struct {
    u8 pad0[0x7C];
    u8 unk7C;
} Actor;

extern Game D_800EC410_game;
extern Rec *D_800B4DB0_monParams;
extern char D_800B02F4_strLive[];
extern char D_800B02FC_strSpeed[];
extern char D_800B0304_strAttack[];
extern char D_800B030C_strAlert[];
extern char D_800B0314_strMonkeyLevel[];

extern void func_80082310(s32);
extern void Font_DrawString_8008231C(char *, s32, s32, s32);
extern s32 Font_StringWidth_800822C4(char *);
extern void Radar_DrawStatPips_80060244(s32, s32);
extern void Radar_DrawFrame_80060354(s32, s32, s32, s32);

void Radar_DrawMonkeyInfo_80060468(Actor *a) {
    Rec *r;
    Prim *p;
    u32 *ot;
    char *s;
    s16 n;
    s32 d;
    s32 v;
    s32 h;
    s32 t;

    if (a == 0) {
        return;
    }
    func_80082310(0);
    r = &D_800B4DB0_monParams[a->unk7C];
    Font_DrawString_8008231C(D_800B02F4_strLive, 0x38, 0x18, 2);
    Font_DrawString_8008231C(r->unk5E, 0x20, 0x30, 2);
    n = r->unk1C / 1000;
    d = (s16)(n % 10);
    s = D_800B0314_strMonkeyLevel;
    while (*s != 0) {
        s++;
    }
    if (d < 6) {
        s[-1] = d + 0x6A;
    } else {
        s[-1] = d + 0x74;
    }
    Font_DrawString_8008231C(D_800B0314_strMonkeyLevel, 0xC4 - Font_StringWidth_800822C4(D_800B0314_strMonkeyLevel), 0x40, 2);
    Font_DrawString_8008231C(D_800B02FC_strSpeed, 0xE0, 0x20, 2);
    Font_DrawString_8008231C(D_800B0304_strAttack, 0xE0, 0x30, 2);
    Font_DrawString_8008231C(D_800B030C_strAlert, 0xE0, 0x40, 2);
    Font_DrawString_8008231C(r->unk6A, (0x180 - Font_StringWidth_800822C4(r->unk6A)) / 2, 0xC8, 2);

    p = D_800EC410_game.prim;
    ot = &((OtBuf *)D_800EC410_game.db[0].ot)[D_800EC410_game.bufIdx].ot[4096];
    p->len = 5;
    p->mode = 0xE100023A;
    p->code = 0x67;
    p->wh = 0x180018;
    p->xy = 0x100020;
    p->u = (D_800EC410_game.frame & 0x10) ? 0 : 0x18;
    p->v = 0xA8;
    p->clut = 0x75EB;
    addPrim24(ot, p);
    p++;
    D_800EC410_game.prim = p;

    v = r->unk1C;
    h = v / 100;
    Radar_DrawStatPips_80060244(0, h % 10);
    t = v / 10;
    Radar_DrawStatPips_80060244(1, t - h * 10);
    Radar_DrawStatPips_80060244(2, v - t * 10);
    Radar_DrawFrame_80060354(0x1C, 0x14, Font_StringWidth_800822C4(D_800B02F4_strLive) + 0x20, 0x18);
    Radar_DrawFrame_80060354(0x1C, 0x2C, 0xB0, 0x28);
    Radar_DrawFrame_80060354(0xDC, 0x1C, 0x80, 0x38);
    Radar_DrawFrame_80060354(0x1C, 0xC4, 0x140, 0x18);
}
