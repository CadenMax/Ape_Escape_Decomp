#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u8 tag[3], len;
    u32 code;
} Mode;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern s16 D_80136CF0_page;
extern char D_80136D18_noticeWords[][0x20];
extern void Text_SetPos_8008DE90(s16, s16);
extern void Text_Print_8008DEA8(char *);
extern s32 Text_Width_8008DEFC(char *);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }
static inline void addp2(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

s32 NoticeScreen_DrawNoticePages_801362B8(void) {
    Sprt *t;
    s32 x;

    t = (Sprt *)D_800EC410_game.prim;

    if (D_80136CF0_page == 0) {
        x = 0x28;
        Text_SetPos_8008DE90(x, 0x46);
        Text_Print_8008DEA8(D_80136D18_noticeWords[0]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[0]) + 8;
        Text_SetPos_8008DE90(x, 0x46);
        Text_Print_8008DEA8(D_80136D18_noticeWords[1]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[1]) + 8;
        Text_SetPos_8008DE90(x, 0x46);
        Text_Print_8008DEA8(D_80136D18_noticeWords[2]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[2]) + 8;
        Text_SetPos_8008DE90(x, 0x46);
        Text_Print_8008DEA8(D_80136D18_noticeWords[3]);
        x = 0x28;
        Text_SetPos_8008DE90(x, 0x5A);
        Text_Print_8008DEA8(D_80136D18_noticeWords[4]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[4]) + 8;
        Text_SetPos_8008DE90(x, 0x5A);
        Text_Print_8008DEA8(D_80136D18_noticeWords[5]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[5]) + 8;
        Text_SetPos_8008DE90(x, 0x5A);
        Text_Print_8008DEA8(D_80136D18_noticeWords[6]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[6]) + 8;
        Text_SetPos_8008DE90(x, 0x5A);
        Text_Print_8008DEA8(D_80136D18_noticeWords[7]);
        x = 0x28;
        Text_SetPos_8008DE90(x, 0x6E);
        Text_Print_8008DEA8(D_80136D18_noticeWords[8]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[8]) + 8;
        Text_SetPos_8008DE90(x, 0x6E);
        Text_Print_8008DEA8(D_80136D18_noticeWords[9]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[9]) + 8;
        Text_SetPos_8008DE90(x, 0x6E);
        Text_Print_8008DEA8(D_80136D18_noticeWords[10]);
        x += Text_Width_8008DEFC(D_80136D18_noticeWords[10]) + 12;
        Text_SetPos_8008DE90(x, 0x6E);
        Text_Print_8008DEA8(D_80136D18_noticeWords[11]);
        t = (Sprt *)D_800EC410_game.prim;
        *(u32 *)&t->r = 0x808080;
        t->len = 4;
        t->code = 0x64;
        t->x = 0xC0;
        t->y = 0x80;
        t->w = 0xC0;
        t->h = 0x80;
        t->clut = 0x3FD8;
        t->u = 0;
        t->v = 0;
        addp2(D_800EC410_game.ot, t);
        t++;
        ((Mode *)t)->len = 1;
        ((Mode *)t)->code = 0xE1000286;
        addp2(D_800EC410_game.ot, t);
        t = (Sprt *)((u8 *)t + 8);
    } else {
        *(u32 *)&t->r = 0x808080;
        t->len = 4;
        t->code = 0x64;
        t->x = 0x20;
        t->y = 0x10;
        t->w = 0xFF;
        t->h = 0xF0;
        t->clut = 0x3F98;
        t->u = 0;
        t->v = 0;
        addp(D_800EC410_game.ot, t);
        t++;
        ((Mode *)t)->len = 1;
        ((Mode *)t)->code = 0xE1000288;
        addp(D_800EC410_game.ot, t);
        t = (Sprt *)((u8 *)t + 8);
        *(u32 *)&t->r = 0x808080;
        t->len = 4;
        t->code = 0x64;
        t->x = 0x11F;
        t->y = 0x10;
        t->w = 0x40;
        t->h = 0xF0;
        t->clut = 0x3F98;
        t->u = 0;
        t->v = 0;
        addp(D_800EC410_game.ot, t);
        t++;
        ((Mode *)t)->len = 1;
        ((Mode *)t)->code = 0xE100028A;
        addp(D_800EC410_game.ot, t);
        t = (Sprt *)((u8 *)t + 8);
    }

    D_800EC414_gamePrim = (u8 *)t;
    return 0;
}
