#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 rgbc;
    u32 xy;
    u32 uvclut;
    u32 wh;
} Sprt;

typedef struct {
    u8 tag[3], len;
    u32 mode;
} Mode;

typedef struct {
    s16 x;
    s16 y;
    s16 tx;
    s16 ty;
    u32 uvclut;                         // the label sprite's u0/v0/clut word
} Unk800B2724;

extern Game D_800EC410_game;
extern Unk800B2724 D_800B2724_pauseLabels[];
extern s8 D_800BF034_pause;
extern s32 Stage_IsTimed_80097758(void);
extern s32 Pause_ButtonEnabled_800820C4(s32);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void Pause_DrawLabels_80081DE8(void) {
    u8 *p = D_800EC410_game.prim;
    u32 *ot = (u32 *)((u8 *)&((OtBuf *)D_800EC410_game.db[0].ot)[D_800EC410_game.bufIdx] + 0x4000);
    s32 i;
    u32 c;

    if (Stage_IsTimed_80097758() != 0 && D_800BF034_pause != 2) {
        return;
    }

    for (i = 0; i < 4; i++) {
        if (Pause_ButtonEnabled_800820C4(i)) {
            ((Sprt *)p)->len = 4;
            ((Sprt *)p)->rgbc = 0x64808080;
        } else {
            ((Sprt *)p)->len = 4;
            ((Sprt *)p)->rgbc = 0x64202020;
        }

        D_800B2724_pauseLabels[i].tx = (D_800B2724_pauseLabels[i].tx * 2 + D_800B2724_pauseLabels[i].x) / 3;
        D_800B2724_pauseLabels[i].ty = (D_800B2724_pauseLabels[i].ty * 2 + D_800B2724_pauseLabels[i].y) / 3;
        ((Sprt *)p)->xy = ((u32 *)D_800B2724_pauseLabels)[i * 3 + 1];
        ((Sprt *)p)->uvclut = ((u32 *)D_800B2724_pauseLabels)[i * 3 + 2];
        ((Sprt *)p)->wh = 0x100080;
        addp(ot, p);
        p += 0x14;
    }

    ((Mode *)p)->len = 1;
    ((Mode *)p)->mode = 0xE100021A;
    addp(ot, p);
    p += 8;
    D_800EC410_game.prim = p;
}
