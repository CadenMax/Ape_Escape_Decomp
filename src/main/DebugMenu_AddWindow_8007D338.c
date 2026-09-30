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
extern u16 D_800BF022;
extern Struct800F5330 D_800F5330_debugWindows[];
extern s32 DebugMenu_TextLen_8007D30C(void *);

// Opens a debug-menu window {x, y, items} and returns its index.
s32 DebugMenu_AddWindow_8007D338(Struct8005C9D4 *arg0) {
    Struct800F5330 *p;
    Struct7D338Item *item;
    s32 max;
    s32 w;
    s16 h;
    s32 q;

    item = arg0->unk4;
    max = 0;
    if (D_800BF020_debugWindowCount >= 6) {
        return -1;
    }
    p = &D_800F5330_debugWindows[D_800BF020_debugWindowCount];
    p->hdr = *arg0;
    p->unkC = 1;
    p->unkD = 2;
    p->unk18 = 0x11;
    p->unk1A = 0xF;
    p->unk1E = -1;
    p->unkF = -1;
    p->unk12 = 0;
    p->unk10 = 0;
    p->unk1F = 0;
    p->unk1C = 0x5C2;
    p->unkE = 0;
    while (item->unk0 != 0) {
        w = DebugMenu_TextLen_8007D30C(item->unk4);
        if (item->unk0 & 0x6000) {
            w += 5;
        }
        if (max < w) {
            max = w;
        }
        if (p->unkF == -1 && (item->unk0 & 0x8000)) {
            p->unkF = p->unkE;
        }
        item++;
        p->unkE++;
    }
    if (p->unkF == -1) {
        p->unkC = 2;
    } else {
        p->unk18 += 0x12;
        D_800BF022 = D_800BF020_debugWindowCount;
    }
    p->unk22 = p->hdr.unk0 + p->unk18;
    p->unk24 = p->hdr.unk2 + p->unk1A;
    p->unk8 = p->unk18 + (max + 1) * 8;
    h = (p->unk1A + p->unkE * 5) * 2 - 5;
    p->unkA = h;
    if (p->hdr.unk2 + h >= 0xF0) {
        p->hdr.unk2 -= (p->hdr.unk2 + h) - 0xE8;
    }
    p->unk14 = 0;
    q = p->unkA / 4;
    p->unk16 = q;
    if (q < 0x10) {
        p->unk16 = 0x10;
    }
    D_800BF020_debugWindowCount++;
    return D_800BF020_debugWindowCount - 1;
}
