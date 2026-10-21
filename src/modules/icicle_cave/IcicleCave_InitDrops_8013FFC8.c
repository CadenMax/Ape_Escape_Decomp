#include "ctx.h"
#include "game.h"

typedef struct {
    u16 magic;
    u8  unk2;                           // third magic byte: must be 0x46 'F' (".EF" with magic 0x452E)
    u8  unk3;
    u8  count;
    u8  unk5;
    u8  unk6;
    u8  unk7;
} EfHdr;

typedef struct {
    u16 unk0;
    u16 x;                              // 0x02 drop source position
    u16 y;                              // 0x04
    u16 z;                              // 0x06
    u16 unk8;
    u16 reload;                         // 0x0A wait in frames before the next drop (copied to the slot's reload); UpdateDrops counts it down only while no drop is falling or splashing, so it runs from the end of one drop to the start of the next
    u16 unkC;
    u16 unkE;
} EfEntry;

typedef struct {
    u16 x;                              // 0x00 current position (UpdateDrops Puff.x)
    u16 y;                              // 0x02 (Puff.y)
    u16 z;                              // 0x04 (Puff.z)
    s16 gy;                             // 0x06 ground height under the source (Ground_GetHeight); the drop lands there (Puff.gy)
    u16 sx;                             // 0x08 start position (Puff.sx)
    u16 sy;                             // 0x0A (Puff.sy)
    u16 sz;                             // 0x0C (Puff.sz)
    u8  active;                         // 0x0E 0 = waiting for timer (Puff.active)
    u8  unkF;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    s16 timer;                          // 0x18 frames until the next drop (Puff.timer)
    u16 reload;                         // 0x1A timer reload (Puff.reload)
    u16 unk1C;
    u16 unk1E;
} DripSlot;

extern DripSlot D_801422E8_dripSources[];
extern u8 D_801426E8_dripCount;
extern Game D_800EC410_game;
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

// Room 0x20 only (SNOWYB3). Room 0x1E has no handler table and room 0x1F only the vehicle placer.
s32 IcicleCave_InitDrops_8013FFC8(void) {
    EfHdr *hdr;
    EfEntry *entries;
    EfEntry *e;
    DripSlot *d;
    s32 i;
    s16 groundY;
    u16 t;

    D_801426E8_dripCount = 0;
    hdr = (EfHdr *)D_800EC410_game.effData;
    entries = (EfEntry *)((u8 *)hdr + 8);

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
        d->active = 0;
        t = e->x;
        d->x = t;
        d->sx = t;
        t = e->y;
        d->y = t;
        d->sy = t;
        t = e->z;
        d->z = t;
        d->sz = t;
        groundY = Ground_GetHeight_80043420((s16)e->x, (s16)e->y + 0x200, (s16)e->z);
        d->gy = groundY;

        if (groundY < (s16)e->y) {
            d->gy = Ground_GetHeight_80043420((s16)e->x, (s16)e->y + 0x1000, (s16)e->z);
        }

        d->timer = 1;
        d->reload = e->reload;
    }

    return 0;
}
