#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Tpage;

typedef struct {
    s16 row;                            // transfer row the sprite belongs to (0 monkeys, 1 items); lit when it equals D_8013F2B8_transferRow in state 0x1D
    s16 tpageX;                         // texture page VRAM x (getTPage x)
    s16 tpageY;                         // texture page VRAM y (getTPage y)
    u16 clutX;                          // CLUT VRAM x (getClut x)
    u16 clutY;                          // CLUT VRAM y (getClut y)
    u16 x;                              // screen x
    u16 y;                              // screen y (drawn at +0x10)
    u16 w;                              // sprite width
    u16 h;                              // sprite height
    u8 u;                               // texture u
    u8 pad13;
    u8 v;                               // texture v (CardMenu_PocketAnimateIcons_8013EB4C rewrites it per frame)
    u8 pad15;
} Ent;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern s32 D_8013F2B8_transferRow;
extern s16 D_8013AF7E_state;
extern Ent D_8013F2CC_pocketIcons[];

extern void CardMenu_PocketAnimateIcons_8013EB4C(s32);
static inline void addp(Tag *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }


s32 CardMenu_PocketDrawIcons_8013E458(void) {
    u8 *p;
    s32 i;
    s32 t;

    p = D_800EC410_game.prim;

    for (i = 0; i < 20; i++) {
        if (D_8013F2CC_pocketIcons[i].row == D_8013F2B8_transferRow && D_8013AF7E_state == 0x1D) {
            ((Sprt *)p)->len = 4;
            ((Sprt *)p)->code = 0x65;
        } else {
            ((Sprt *)p)->len = 4;
            ((Sprt *)p)->code = 0x64;
            ((Sprt *)p)->r = 0x30;
            ((Sprt *)p)->g = 0x30;
            ((Sprt *)p)->b = 0x30;
        }

        ((Sprt *)p)->clut = (D_8013F2CC_pocketIcons[i].clutY << 6) | ((D_8013F2CC_pocketIcons[i].clutX >> 4) & 0x3F);
        ((Sprt *)p)->x = D_8013F2CC_pocketIcons[i].x;
        ((Sprt *)p)->y = D_8013F2CC_pocketIcons[i].y + 0x10;
        ((Sprt *)p)->w = D_8013F2CC_pocketIcons[i].w;
        t = D_8013F2CC_pocketIcons[i].h;
        ((Sprt *)p)->h = t;
        ((Sprt *)p)->u = D_8013F2CC_pocketIcons[i].u;
        ((Sprt *)p)->v = D_8013F2CC_pocketIcons[i].v;
        {
            Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
            u32 t = getaddr24(ot);
            setaddr24(ot, (u32)p << 8);
            setaddr24(p, t);
        }

        p += sizeof(Sprt);
        ((Tpage *)p)->len = 1;
        t = D_8013F2CC_pocketIcons[i].tpageY & 0x100;
        ((Tpage *)p)->code = (t >> 4) | ((D_8013F2CC_pocketIcons[i].tpageX & 0x3FF) >> 6) | ((D_8013F2CC_pocketIcons[i].tpageY & 0x200) << 2) | 0xE1000200;
        {
            Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
            u32 t = getaddr24(ot);
            setaddr24(ot, (u32)p << 8);
            setaddr24(p, t);
        }

        p += sizeof(Tpage);
    }

    D_800EC414_gamePrim = p;
    CardMenu_PocketAnimateIcons_8013EB4C(1);
    return 0;
}
