#include "ctx.h"
#include "game.h"

typedef struct Fade {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u16 unk8;
    u16 unkA;
} Fade;

typedef struct OTag {
    u32 addr : 24;
    u32 len : 8;
} OTag;

typedef struct Poly {
    u32 addr : 24;
    u32 len : 8;
    u32 rgbc;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad1E;
    u32 xy3;
    u16 uv3;
    u16 pad26;
} Poly;

extern u8 D_800B2972_coinRiseTimer;
extern Fade D_800E0880_countdown;
extern Game D_800EC410_game;
extern s32 Stage_IsTimed_80097758(void);

void Countdown_Draw_800984C8(void) {
    Fade *f;
    Poly *p;
    OTag *ot;
    s32 flag;
    s32 n;
    s32 sz;
    s32 w;
    s32 h;
    s32 col;
    s32 x;
    s32 y;

    flag = 0;
    if (D_800B2972_coinRiseTimer != 0) {
        flag = 1;
    } else if (Stage_IsTimed_80097758() == 0) {
        return;
    }
    if (D_800E0880_countdown.unk0 == 0) {
        return;
    }
    if (--D_800E0880_countdown.unk1 == 0) {
        if (D_800E0880_countdown.unk0 == 5) {
            D_800E0880_countdown.unk0 = 0;
            return;
        }
        D_800E0880_countdown.unk0 = 5;
        D_800E0880_countdown.unk1 = 8;
        D_800E0880_countdown.unk2 = 0xFF;
    }
    n = 4;
    sz = D_800E0880_countdown.unk2;
    p = D_800EC410_game.prim;
    ot = (OTag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    do {
        f = &D_800E0880_countdown;
        if (D_800E0880_countdown.unk0 == 5) {
            w = (0xFF - sz) * 2 + 0x100;
            col = f->unk1 * 8 + 0x40;
            n = 0;
            h = (f->unk1 >> 1) + 1;
        } else {
            col = 0x80 - f->unk1 * 8;
            if (!flag) {
                w = f->unk6 + sz;
                h = f->unk7 + sz;
            } else {
                w = f->unk6 * 2 + sz;
                h = ((f->unk7 * 3) >> 1) + sz;
            }
        }
        if (flag) {
            col = 0xC4;
        }
        p->len = 9;
        p->rgbc = (col << 16) | (col << 8) | col | 0x2E000000;
        x = 0xC0 - w / 2;
        y = 0x80 - h / 2;
        p->xy0 = (y << 16) | (x & 0xFFFF);
        p->xy1 = (y << 16) | ((x + w) & 0xFFFF);
        p->xy2 = ((y + h) << 16) | (x & 0xFFFF);
        p->xy3 = ((y + h) << 16) | ((x + w) & 0xFFFF);
        p->uv0 = (D_800E0880_countdown.unk5 << 8) | D_800E0880_countdown.unk4 | (D_800E0880_countdown.unk8 << 16);
        p->uv1 = (D_800E0880_countdown.unk5 << 8) | (D_800E0880_countdown.unk4 + D_800E0880_countdown.unk6) | (D_800E0880_countdown.unkA << 16);
        p->uv2 = D_800E0880_countdown.unk4 | ((D_800E0880_countdown.unk5 + D_800E0880_countdown.unk7) << 8);
        p->uv3 = ((D_800E0880_countdown.unk5 + D_800E0880_countdown.unk7) << 8) | (D_800E0880_countdown.unk4 + D_800E0880_countdown.unk6);
        sz >>= 1;
        p->addr = ot->addr;
        ot->addr = (u32)p;
        p++;
        if (sz == 0) {
            break;
        }
    } while (--n > 0);
    D_800EC410_game.prim = p;
    D_800E0880_countdown.unk2 >>= 1;
}
