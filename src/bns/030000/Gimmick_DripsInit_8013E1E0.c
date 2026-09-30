#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s8  unkE;
    s8  unkF;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Dst;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Src;

typedef struct {
    u16 magic;
    u8 ver;
    u8 pad3;
    u8 count;
    u8 pad5;
    u8 pad6;
    u8 pad7;
    Src items[1];
} Hdr;

extern Game D_800EC410_game;
extern u8 D_8013F7B0_dripCount[1];
extern Dst D_8013F3B0_dripSources[];
extern s16 Ground_GetHeight_80043420(s32, s32, s32);

// The list comes through Game.soundHeader (0x8254), so that field's name is too narrow. Here it holds a ".EF" list of up to 32 drip sources.
s32 Gimmick_DripsInit_8013E1E0(void) {
    Hdr *hdr;
    Src *items;
    s32 i;
    s16 r;
    s16 t;

    hdr = D_800EC410_game.soundHeader;
    D_8013F7B0_dripCount[0] = 0;
    items = hdr->items;
    if (hdr->magic != 0x452E) {
        return 1;
    }
    if (hdr->ver != 0x46) {
        return 1;
    }
    D_8013F7B0_dripCount[0] = hdr->count;
    if (D_8013F7B0_dripCount[0] > 0x20) {
        D_8013F7B0_dripCount[0] = 0x20;
    }
    for (i = 0; i < D_8013F7B0_dripCount[0]; i++) {
        D_8013F3B0_dripSources[i].unkE = 0;
        t = items[i].unk2;
        D_8013F3B0_dripSources[i].unk0 = t;
        D_8013F3B0_dripSources[i].unk8 = t;
        t = items[i].unk4;
        D_8013F3B0_dripSources[i].unk2 = t;
        D_8013F3B0_dripSources[i].unkA = t;
        t = items[i].unk6;
        D_8013F3B0_dripSources[i].unk4 = t;
        D_8013F3B0_dripSources[i].unkC = t;
        r = Ground_GetHeight_80043420(items[i].unk2, items[i].unk4 + 0x200, items[i].unk6);
        D_8013F3B0_dripSources[i].unk6 = r;
        if (r < items[i].unk4) {
            D_8013F3B0_dripSources[i].unk6 = Ground_GetHeight_80043420(items[i].unk2, items[i].unk4 + 0x1000, items[i].unk6);
        }
        D_8013F3B0_dripSources[i].unk18 = 1;
        D_8013F3B0_dripSources[i].unk1A = items[i].unkA;
    }
    return 0;
}
