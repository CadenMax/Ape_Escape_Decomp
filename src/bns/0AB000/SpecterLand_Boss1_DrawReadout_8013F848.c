#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} Tag;

typedef struct {
    Tag tag;
    u32 code;
    u32 xy0;
    u32 xy1;
} LineW;

typedef struct {
    Tag tag;
    u32 tpage;
    u32 code;
    u32 xy;
    u32 uvclut;
    u32 wh;
} TSprt;

typedef struct {
    s32 cur;
    s32 timer;
    u8 seed[0x12];
    u8 len[0x12];
} Hack;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern s32 D_801408C0_bossCtl;
extern Hack D_80140D30_readout;
extern u16 D_800AE9D0_rand1;

void SpecterLand_Boss1_DrawReadout_8013F848(void) {
    u8 *p;
    Tag *ot;
    s32 i;
    s32 j;
    s32 n;
    s32 old;
    u32 y;
    u32 x;
    u16 r;

    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    p = D_800EC410_game.prim;
    if ((D_801408C0_bossCtl & 7) < 4) {
        p[3] = 3;
        ((LineW *)p)->code = 0x420C280A;
        ((LineW *)p)->xy0 = ((D_80140D30_readout.cur * 6 + 0x5C) << 16) | (D_80140D30_readout.len[D_80140D30_readout.cur] * 3 + 0xFC);
        ((LineW *)p)->xy1 = ((D_80140D30_readout.cur * 6 + 0x5C) << 16) | (D_80140D30_readout.len[D_80140D30_readout.cur] * 3 + 0xFF);
        ((Tag *)p)->addr = ot[1].addr;
        ot[1].addr = (u32)p;
        p += sizeof(LineW);
    }
    for (i = 0; i < 0x12; i++) {
        r = D_80140D30_readout.seed[i];
        for (j = 0; j < D_80140D30_readout.len[i]; j++) {
            r = r * 5 + 1;
            p[3] = 5;
            ((TSprt *)p)->tpage = 0xE1000228;
            ((TSprt *)p)->code = 0x660C280A;
            ((TSprt *)p)->xy = ((i * 6 + 0x58) << 16) | (u16)(j * 3 + 0xFC);
            ((TSprt *)p)->wh = 0x50002;
            ((TSprt *)p)->uvclut = 0x3877B800 | ((r & 7) << 2);
            ((Tag *)p)->addr = ot[1].addr;
            ot[1].addr = (u32)p;
            p += sizeof(TSprt);
        }
    }
    n = 0;
    if (D_80140D30_readout.timer != 0) {
        if (--D_80140D30_readout.timer == 0) {
            n = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 1) + 1;
        }
    } else {
        D_80140D30_readout.len[D_80140D30_readout.cur]++;
        if (D_80140D30_readout.len[D_80140D30_readout.cur] >= 6 && (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0xF) == 0) {
            D_80140D30_readout.timer = ((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F;
        }
        if (D_80140D30_readout.len[D_80140D30_readout.cur] >= 0x1E) {
            n = 1;
        }
    }
    while (n != 0) {
        {
        s32 k;
        k = D_800AE9D0_rand1;
        D_80140D30_readout.cur++;
        k = D_800AE9D0_rand1 = k * 5 + 1;
        if (((k >> 8) & 0x1F) == 0) {
            D_80140D30_readout.cur = 0;
            {
                u8 *q;
                for (i = 0x11, q = (u8 *)&D_80140D30_readout + 0x11; i >= 0; i--, q--) {
                    q[0x1A] = 0;
                }
            }
        } else if (D_80140D30_readout.cur >= 0x12) {
            D_80140D30_readout.cur--;
            for (i = 0; i < 0x11; i++) {
                D_80140D30_readout.seed[i] = D_80140D30_readout.seed[i + 1];
                D_80140D30_readout.len[i] = D_80140D30_readout.len[i + 1];
            }
        }
        }
        D_80140D30_readout.len[D_80140D30_readout.cur] = 0;
        n--;
        D_80140D30_readout.seed[D_80140D30_readout.cur] = (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8;
    }
    D_800EC414_gamePrim = p;
}
