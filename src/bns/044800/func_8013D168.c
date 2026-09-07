#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Ent {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    AnimEntry *unk88;
    char pad8C[0x94 - 0x8C];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xA8 - 0x9A];
    s16 unkA8;
} Ent;

void func_8013D168(Ent *e) {
    e->unk80 = 3;
    e->unk7F = 1;
    e->unk5C = e->unk88[1].unk0;
    e->unkA8 = 0x14;
    e->unk98 = 0;
    e->unk96 = 0;
    e->unk94 = 0;
    e->unk5C = e->unk88[e->unk7F].unk0 + 0xA;
}
