#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    void *unk4;
} Struct8005C9D4;

typedef struct {
    u16 unk0;
    s16 unk2;
    void *unk4;
    s32 unk8[7];
} Struct7D338Item;

typedef struct {
    Struct8005C9D4 hdr;
    s16 unk8;
    s16 unkA;
    s8 unkC;
    s8 unkD;
    s8 unkE;
    s8 unkF;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s8 unk1E;
    s8 unk1F;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s32 unk28;
} Struct800F5330;

extern u16 D_800BF020_debugWindowCount;
extern u16 D_800BF022_debugFocusWindow;
extern Struct800F5330 D_800F5330_debugWindows[];
extern s32 DebugMenu_TextLen_8007D30C(void *);

// Opens a debug-menu window {x, y, items} and returns its index.
s32 DebugMenu_AddWindow_8007D338(Struct8005C9D4 *def) {
    Struct800F5330 *win;
    Struct7D338Item *item;
    s32 max;
    s32 w;
    s16 h;
    s32 q;

    item = def->unk4;
    max = 0;
    if (D_800BF020_debugWindowCount >= 6) {
        return -1;
    }
    win = &D_800F5330_debugWindows[D_800BF020_debugWindowCount];
    win->hdr = *def;
    win->unkC = 1;
    win->unkD = 2;
    win->unk18 = 0x11;
    win->unk1A = 0xF;
    win->unk1E = -1;
    win->unkF = -1;
    win->unk12 = 0;
    win->unk10 = 0;
    win->unk1F = 0;
    win->unk1C = 0x5C2;
    win->unkE = 0;
    while (item->unk0 != 0) {
        w = DebugMenu_TextLen_8007D30C(item->unk4);
        if (item->unk0 & 0x6000) {
            w += 5;
        }
        if (max < w) {
            max = w;
        }
        if (win->unkF == -1 && (item->unk0 & 0x8000)) {
            win->unkF = win->unkE;
        }
        item++;
        win->unkE++;
    }
    if (win->unkF == -1) {
        win->unkC = 2;
    } else {
        win->unk18 += 0x12;
        D_800BF022_debugFocusWindow = D_800BF020_debugWindowCount;
    }
    win->unk22 = win->hdr.unk0 + win->unk18;
    win->unk24 = win->hdr.unk2 + win->unk1A;
    win->unk8 = win->unk18 + (max + 1) * 8;
    h = (win->unk1A + win->unkE * 5) * 2 - 5;
    win->unkA = h;
    if (win->hdr.unk2 + h >= 0xF0) {
        win->hdr.unk2 -= (win->hdr.unk2 + h) - 0xE8;
    }
    win->unk14 = 0;
    q = win->unkA / 4;
    win->unk16 = q;
    if (q < 0x10) {
        win->unk16 = 0x10;
    }
    D_800BF020_debugWindowCount++;
    return D_800BF020_debugWindowCount - 1;
}
