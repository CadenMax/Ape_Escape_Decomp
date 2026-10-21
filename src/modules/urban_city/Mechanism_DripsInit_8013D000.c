#include "ctx.h"
#include "game.h"

typedef struct Actor {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x32 - 0x6];
    u8 unk32;
    u8 unk33;
    u8 pad34[4];
    s32 unk38;
    u8 pad3C[4];
    s32 unk40;
} Actor;

typedef struct SndEntry {
    s16 unk0; // 0x0
    s16 x;                              // 0x02 drip source position
    s16 y;                              // 0x04
    s16 z;                              // 0x06
    s16 unk8; // 0x8
    s16 reload;                         // 0x0A frames between drips (copied to the slot's reload)
    s16 unkC; // 0xC
    s16 unkE; // 0xE
} SndEntry;

typedef struct SndHeader {
    u16 magic;                          // 0x00 0x452E (".E"), checked with unk2 == 0x46 ('F'): a ".EF" list
    u8 unk2;                            // must be 0x46 'F' (".EF" with magic), else the init returns 1 with no drips
    u8 unk3; // 0x3
    u8 count;                           // 0x04 drip sources in the list (clamped to 0x20)
    u8 pad5[3]; // 0x5
    SndEntry items[1];                  // 0x08 the 0x10-byte source records
} SndHeader;

typedef struct SndSlot {
    s16 x;                              // 0x00 current position (DripsUpdate Puff.x)
    s16 y;                              // 0x02 (Puff.y)
    s16 z;                              // 0x04 (Puff.z)
    s16 gy;                             // 0x06 ground height under the source (Ground_GetHeight); the drip lands there (Puff.gy)
    s16 sx;                             // 0x08 start position (Puff.sx)
    s16 sy;                             // 0x0A (Puff.sy)
    s16 sz;                             // 0x0C (Puff.sz)
    s8 active;                          // 0x0E 0 = waiting for timer (Puff.active)
    s8 padF[0x18 - 0xF]; // 0x0F
    s16 timer;                          // 0x18 frames until the next drip (Puff.timer)
    s16 reload;                         // 0x1A timer reload (Puff.reload)
    s8 pad1C[4]; // 0x1C
} SndSlot;

extern Game D_800EC410_game;
extern u8 D_801418F0_dripCount;
extern SndSlot D_801414F0_drips[];

extern s32 Ground_GetHeight_80043420(s32, s32, s32);

s32 Mechanism_DripsInit_8013D000(Actor *actor) {
    SndHeader *hdr;
    SndEntry *ent;
    s32 i;
    s16 tmp;

    D_801418F0_dripCount = 0;
    hdr = D_800EC410_game.effData;
    ent = hdr->items;

    if ((hdr->magic != 0x452E) || (hdr->unk2 != 0x46)) {
        return 1;
    }

    D_801418F0_dripCount = hdr->count;
    if (D_801418F0_dripCount > 0x20) {
        D_801418F0_dripCount = 0x20;
    }

    for (i = 0; i < D_801418F0_dripCount; i++) {
        D_801414F0_drips[i].active = 0;
        tmp = ent[i].x;
        D_801414F0_drips[i].x = tmp;
        D_801414F0_drips[i].sx = tmp;
        tmp = ent[i].y;
        D_801414F0_drips[i].y = tmp;
        D_801414F0_drips[i].sy = tmp;
        tmp = ent[i].z;
        D_801414F0_drips[i].z = tmp;
        D_801414F0_drips[i].sz = tmp;
        D_801414F0_drips[i].gy = Ground_GetHeight_80043420(ent[i].x, ent[i].y + 0x200, ent[i].z);
        if (D_801414F0_drips[i].gy < ent[i].y) {
            D_801414F0_drips[i].gy = Ground_GetHeight_80043420(ent[i].x, ent[i].y + 0x1000, ent[i].z);
        }

        D_801414F0_drips[i].timer = 1;
        D_801414F0_drips[i].reload = ent[i].reload;
    }

    return 0;
}
