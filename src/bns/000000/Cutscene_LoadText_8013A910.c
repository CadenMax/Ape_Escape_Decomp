#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u32 unk0;
    u16 off;
    u16 count;
} MenuEntry;

extern s32 D_8013C780_textIdx;
extern s32 D_8013C784_textCount;
extern MenuEntry *D_8013C7C8_textEntries;
extern Rect D_8013C770_textClutRect;
extern u16 D_8013C788_savedTextClut[];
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

    D_8013C7C8_textEntries = (MenuEntry *)(arg0 + 1);
    D_8013C780_textIdx = 0;
    D_8013C784_textCount = n;
    for (i = 0; i < D_8013C784_textCount; i++) {
        cnt = 1;
        text = (u8 *)arg0 + D_8013C7C8_textEntries[i].off;
        for (j = 0; j < D_8013C7C8_textEntries[i].count; j++) {
            if (text[j] == 0xD && j > 0 && text[j - 1] >= 0x10) {
                text[j] = 0;
                cnt++;
            }
        }
        D_8013C7C8_textEntries[i].count = cnt;
    }
    r = D_8013C770_textClutRect;
    func_800289F8(&r, D_8013C788_savedTextClut);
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
