#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

extern s16 D_800BCF46;
extern s32 D_800BCE88;
extern s16 D_800BCF30;
extern s16 D_800BCF32;
extern u16 D_800BCE04;
extern u8 *D_800BCE4C;
extern u16 D_8012ED38[];
extern u16 D_8012ED44[];
extern u16 D_8012ED50[];
extern u8 D_8012F198[];
extern void Boxing_PlaySE_80112038(s32);
extern void Boxing_PrintText_80104BA4(u8 *);
extern void Boxing_DrawMenu_801154EC(u16 *, s32, Rect *);
extern void Boxing_DrawFrame_80114F98(Rect *, u8 *, s32);

s32 Boxing_PauseMenu_80115728(void) {
    Rect r;
    u16 *tbl;
    s16 old;
    s16 n;

    if (D_800BCF46 != 0) {
        if (D_800BCE88 & 0x800) {
            D_800BCF30 = 0;
            D_800BCF32 = 0;
            Boxing_PlaySE_80112038(2);
            D_800BCF46 ^= 1;
        }
    } else {
        if (D_800BCE88 & 0x860) {
            Boxing_PlaySE_80112038(2);
            if (D_800BCF30 == 1) {
                D_800BCE04 |= 0xC800;
                return 1;
            }
            D_800BCF46 ^= 1;
        }
    }
    if (D_800BCF46 != 0) {
        return 0;
    }
    D_800BCF32++;
    old = D_800BCF30;
    switch (D_800BCE04 & 0x1010) {
    default:
        tbl = D_8012ED38;
        break;
    case 0x10:
        tbl = D_8012ED44;
        break;
    case 0x1000:
        tbl = D_8012ED50;
        break;
    }
    n = tbl[0];
    if (D_800BCE88 & 0x1000) {
        D_800BCF30--;
    }
    if (D_800BCE88 & 0x4000) {
        D_800BCF30++;
    }
    if (D_800BCF30 < 0) {
        D_800BCF30 = 0;
    }
    if (D_800BCF30 >= n) {
        D_800BCF30 = n - 1;
    }
    if (old != D_800BCF30) {
        Boxing_PlaySE_80112038(1);
    }
    Boxing_PrintText_80104BA4(D_8012F198);
    Boxing_DrawMenu_801154EC(tbl, D_800BCF32, &r);
    r.y = 0x58;
    r.h = 0x3E;
    Boxing_DrawFrame_80114F98(&r, D_800BCE4C + 0x38, 0xF);
    return 0;
}
