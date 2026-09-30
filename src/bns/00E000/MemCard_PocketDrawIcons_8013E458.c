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
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u8 unk12;
    u8 pad13;
    u8 unk14;
    u8 pad15;
} Ent;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern s32 D_8013F2B8_transferRow;
extern s16 D_8013AF7E_state;
extern Ent D_8013F2CC_pocketIcons[];

extern void MemCard_PocketAnimateIcons_8013EB4C(s32);
static inline void addp(Tag *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }


s32 MemCard_PocketDrawIcons_8013E458(void) {
    u8 *p;
    s32 i;
    s32 t;

    p = D_800EC410_game.prim;
    for (i = 0; i < 20; i++) {
        if (D_8013F2CC_pocketIcons[i].unk0 == D_8013F2B8_transferRow && D_8013AF7E_state == 0x1D) {
            ((Sprt *)p)->len = 4;
            ((Sprt *)p)->code = 0x65;
        } else {
            ((Sprt *)p)->len = 4;
            ((Sprt *)p)->code = 0x64;
            ((Sprt *)p)->r = 0x30;
            ((Sprt *)p)->g = 0x30;
            ((Sprt *)p)->b = 0x30;
        }
        ((Sprt *)p)->clut = (D_8013F2CC_pocketIcons[i].unk8 << 6) | ((D_8013F2CC_pocketIcons[i].unk6 >> 4) & 0x3F);
        ((Sprt *)p)->x = D_8013F2CC_pocketIcons[i].unkA;
        ((Sprt *)p)->y = D_8013F2CC_pocketIcons[i].unkC + 0x10;
        ((Sprt *)p)->w = D_8013F2CC_pocketIcons[i].unkE;
        t = D_8013F2CC_pocketIcons[i].unk10;
        ((Sprt *)p)->h = t;
        ((Sprt *)p)->u = D_8013F2CC_pocketIcons[i].unk12;
        ((Sprt *)p)->v = D_8013F2CC_pocketIcons[i].unk14;
        {
            Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
            u32 t = getaddr24(ot);
            setaddr24(ot, (u32)p << 8);
            setaddr24(p, t);
        }
        p += sizeof(Sprt);
        ((Tpage *)p)->len = 1;
        t = D_8013F2CC_pocketIcons[i].unk4 & 0x100;
        ((Tpage *)p)->code = (t >> 4) | ((D_8013F2CC_pocketIcons[i].unk2 & 0x3FF) >> 6) | ((D_8013F2CC_pocketIcons[i].unk4 & 0x200) << 2) | 0xE1000200;
        {
            Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
            u32 t = getaddr24(ot);
            setaddr24(ot, (u32)p << 8);
            setaddr24(p, t);
        }
        p += sizeof(Tpage);
    }
    D_800EC414_gamePrim = p;
    MemCard_PocketAnimateIcons_8013EB4C(1);
    return 0;
}
