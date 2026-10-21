#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x;                              // 0x00 current position (DripsUpdate Puff.x)
    s16 y;                              // 0x02 (Puff.y)
    s16 z;                              // 0x04 (Puff.z)
    s16 gy;                             // 0x06 ground height under the source; the drip lands there (Puff.gy)
    s16 sx;                             // 0x08 start position (Puff.sx)
    s16 sy;                             // 0x0A (Puff.sy)
    s16 sz;                             // 0x0C (Puff.sz)
    s8  active;                         // 0x0E 0 = waiting for timer (Puff.active)
    s8  unkF;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 timer;                          // 0x18 frames until the next drip (Puff.timer)
    s16 reload;                         // 0x1A timer reload (Puff.reload)
    s16 unk1C;
    s16 unk1E;
} Dst;

typedef struct {
    s16 unk0;
    s16 x;                              // 0x02 drip source position (same 0x10-byte record as Primitive Ocean's EfEntry and Urban City's SndEntry)
    s16 y;                              // 0x04
    s16 z;                              // 0x06
    s16 unk8;
    s16 reload;                         // 0x0A wait in frames before the next drip; DripsUpdate counts it down only while no drip is falling or splashing, so it runs from the end of one drip to the start of the next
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

// The list comes through Game.effData (0x8254). Here it holds a ".EF" list of up to 32 drip sources.
s32 Mechanism_DripsInit_8013E1E0(void) {
    Hdr *hdr;
    Src *items;
    s32 i;
    s16 r;
    s16 t;

    hdr = D_800EC410_game.effData;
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
        D_8013F3B0_dripSources[i].active = 0;
        t = items[i].x;
        D_8013F3B0_dripSources[i].x = t;
        D_8013F3B0_dripSources[i].sx = t;
        t = items[i].y;
        D_8013F3B0_dripSources[i].y = t;
        D_8013F3B0_dripSources[i].sy = t;
        t = items[i].z;
        D_8013F3B0_dripSources[i].z = t;
        D_8013F3B0_dripSources[i].sz = t;
        r = Ground_GetHeight_80043420(items[i].x, items[i].y + 0x200, items[i].z);
        D_8013F3B0_dripSources[i].gy = r;

        if (r < items[i].y) {
            D_8013F3B0_dripSources[i].gy = Ground_GetHeight_80043420(items[i].x, items[i].y + 0x1000, items[i].z);
        }

        D_8013F3B0_dripSources[i].timer = 1;
        D_8013F3B0_dripSources[i].reload = items[i].reload;
    }

    return 0;
}
