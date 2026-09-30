#include "ctx.h"

typedef struct {
    u32 unk0;
    u16 off;
    u16 count;
} MenuEntry;

extern s32 D_8013C780_textIdx;
extern MenuEntry *D_8013C7C8_textEntries;
extern s32 Cutscene_FindText_8013AD08(u32);
extern s32 Text_WidthUntil_8008DF48(u8 *, s32);
extern void Text_SetPos_8008DE90(s32, s32);
extern void Cutscene_DrawString_8013ADB0(u8 *, s32);
extern void func_8008DAB0(s32, s32, s32);

// The dispatcher passes the packet pointer as arg0, so the u16 [from, to] range test in Cutscene_FindText never matches and no text is drawn as shipped.
void Cutscene_CmdDrawText_8013AB60(u32 arg0) {
    u8 *s;
    u8 *base;
    u8 *text;
    s32 n;
    s32 w, max, y;
    s32 i, j, k;
    s32 idx;
    idx = D_8013C780_textIdx;
    base = (u8 *)D_8013C7C8_textEntries;
    n = ((MenuEntry *)base)[idx].count;
    text = base + (((MenuEntry *)base)[idx].off - 4);

    D_8013C780_textIdx = Cutscene_FindText_8013AD08(arg0);
    if (D_8013C780_textIdx < 0) {
        return;
    }
    max = i = 0;
    if (n != 0) {
    s = text;
    do {
        w = Text_WidthUntil_8008DF48(s, 0);
        while (*s != 0) {
            s++;
        }
        s++;
        if (max < w) {
            max = w;
        }
    } while (++i < n);
    }
    max = (0x180 - max) >> 1;
    for (k = 0; k < 2; k++) {
        j = 0;
        y = 0xBE;
        for (i = 0; i < n; i++) {
            Text_SetPos_8008DE90((s16)(max + k), (s16)(y + k));
            Cutscene_DrawString_8013ADB0(text + j, k ? 0x1F6 : 0x1F0);
            while (text[j] != 0) {
                j++;
            }
            j++;
            func_8008DAB0(0xD, 0, 0);
            y += 0x12;
        }
    }
}
