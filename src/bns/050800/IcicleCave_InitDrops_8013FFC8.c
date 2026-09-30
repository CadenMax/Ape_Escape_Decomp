#include "ctx.h"
#include "game.h"

typedef struct {
    u16 magic;
    u8  unk2;
    u8  unk3;
    u8  count;
    u8  unk5;
    u8  unk6;
    u8  unk7;
} SndHdr;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
} SndEntry;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    s16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8  unkE;
    u8  unkF;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    s16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
} SndDst;

extern SndDst D_801422E8_dripSources[];
extern u8 D_801426E8_dripCount;
extern Game D_800EC410_game;
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

// // Room 0x20 only (SNOWYB3). Room 0x1E has no handler table and room 0x1F only the stage-object spawner.
s32 IcicleCave_InitDrops_8013FFC8(void) {
    SndHdr *hdr;
    SndEntry *entries;
    SndEntry *e;
    SndDst *d;
    s32 i;
    s16 groundY;
    u16 t;

    D_801426E8_dripCount = 0;
    hdr = (SndHdr *)D_800EC410_game.soundHeader;
    entries = (SndEntry *)((u8 *)hdr + 8);
    if (hdr->magic != 0x452E || hdr->unk2 != 0x46) {
        return 1;
    }
    D_801426E8_dripCount = hdr->count;
    if (D_801426E8_dripCount > 0x20) {
        D_801426E8_dripCount = 0x20;
    }
    for (i = 0; i < (s32)D_801426E8_dripCount; i++) {
        d = &D_801422E8_dripSources[i];
        e = &entries[i];
        d->unkE = 0;
        t = e->unk2;
        d->unk0 = t;
        d->unk8 = t;
        t = e->unk4;
        d->unk2 = t;
        d->unkA = t;
        t = e->unk6;
        d->unk4 = t;
        d->unkC = t;
        groundY = Ground_GetHeight_80043420((s16)e->unk2, (s16)e->unk4 + 0x200, (s16)e->unk6);
        d->unk6 = groundY;
        if (groundY < (s16)e->unk4) {
            d->unk6 = Ground_GetHeight_80043420((s16)e->unk2, (s16)e->unk4 + 0x1000, (s16)e->unk6);
        }
        d->unk18 = 1;
        d->unk1A = e->unkA;
    }
    return 0;
}
