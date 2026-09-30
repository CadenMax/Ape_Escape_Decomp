#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u32 unk0;
    u16 off;
    u16 count;
} MenuEntry;

extern s32 D_8013C780;
extern s32 D_8013C784;
extern MenuEntry *D_8013C7C8;
extern Rect D_8013C770;
extern u16 D_8013C788[];
extern void func_800289F8(Rect *, u16 *);
extern void func_80028998(Rect *, u16 *);
extern void func_800286EC(s32);

void Cutscene_LoadText_8013A910(s32 *arg0) {
    Rect r;
    u16 clut[32];
    s32 i, j;
    u8 *text;
    u8 cnt;
    s32 n = arg0[0];

    D_8013C7C8 = (MenuEntry *)(arg0 + 1);
    D_8013C780 = 0;
    D_8013C784 = n;
    for (i = 0; i < D_8013C784; i++) {
        cnt = 1;
        text = (u8 *)arg0 + D_8013C7C8[i].off;
        for (j = 0; j < D_8013C7C8[i].count; j++) {
            if (text[j] == 0xD && j > 0 && text[j - 1] >= 0x10) {
                text[j] = 0;
                cnt++;
            }
        }
        D_8013C7C8[i].count = cnt;
    }
    r = D_8013C770;
    func_800289F8(&r, D_8013C788);
    for (i = 0; i < 32; i++) {
        if (i == 0 || i == 4 || i == 8 || i == 12 || i == 16 || i == 17 || i == 18 || i == 19) {
            clut[i] = 0;
        } else {
            clut[i] = 0x421;
        }
    }
    func_80028998(&r, clut);
    func_800286EC(0);
}
