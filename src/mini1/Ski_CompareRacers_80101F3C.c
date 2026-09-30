#include "ctx.h"

typedef struct Entity {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0x18];
    u16 unk4E;
    u16 unk50;
    u8 pad52[0x4];
    u8 unk56[0x6];
    u16 unk5C;
    u16 unk5E;
} Entity;

extern s32 Ski_CompareTime_8011ED9C(u8 *a, u8 *b);

s16 Ski_CompareRacers_80101F3C(Entity *a, Entity *b) {
    u16 fa;
    u16 fb;

    fa = a->flags;
    fb = b->flags;
    if ((fa | fb) & 0x4000) {
        if ((fa & fb) & 0x4000) {
            return Ski_CompareTime_8011ED9C(b->unk56, a->unk56);
        }
        if (fa & 0x4000) {
            return 1;
        }
        return -1;
    }
    if ((s16)a->unk50 + (s16)a->unk4E != (s16)b->unk50 + (s16)b->unk4E) {
        return (a->unk50 + a->unk4E) - (b->unk50 + b->unk4E);
    }
    if ((s16)a->unk5C != (s16)b->unk5C) {
        return a->unk5C - b->unk5C;
    }
    return a->unk5E - b->unk5E;
}
