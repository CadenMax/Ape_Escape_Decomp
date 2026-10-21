#include "ctx.h"
#include "cutscene.h"

extern s32 D_8013C780_textIdx;
extern s32 D_8013C784_textCount;
extern CutTextEntry *D_8013C7C8_textEntries;
extern CutRect D_8013C770_textClutRect;
extern u16 D_8013C788_savedTextClut[];
extern void StoreImage(CutRect *, u16 *);
extern void LoadImage(CutRect *, u16 *);
extern void DrawSync(s32);

void Cutscene_LoadText_8013A910(s32 *data) {
    CutRect r;
    u16 clut[32];
    s32 i, j;
    u8 *text;
    u8 cnt;
    s32 n = data[0];

    D_8013C7C8_textEntries = (CutTextEntry *)(data + 1);
    D_8013C780_textIdx = 0;
    D_8013C784_textCount = n;
    for (i = 0; i < D_8013C784_textCount; i++) {
        cnt = 1;
        text = (u8 *)data + D_8013C7C8_textEntries[i].off;

        for (j = 0; j < D_8013C7C8_textEntries[i].count; j++) {
            if (text[j] == 0xD && j > 0 && text[j - 1] >= 0x10) {
                text[j] = 0;
                cnt++;
            }
        }

        D_8013C7C8_textEntries[i].count = cnt;
    }

    r = D_8013C770_textClutRect;
    StoreImage(&r, D_8013C788_savedTextClut);

    for (i = 0; i < 32; i++) {
        if (i == 0 || i == 4 || i == 8 || i == 12 || i == 16 || i == 17 || i == 18 || i == 19) {
            clut[i] = 0;
        } else {
            clut[i] = 0x421;
        }
    }

    LoadImage(&r, clut);
    DrawSync(0);
}
