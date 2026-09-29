#include "ctx.h"

typedef struct Entry {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
} Entry;

typedef struct Actor {
    s32 unk00[9];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30[33];
    Entry *unkB4;
} Actor;

extern Entry D_80143780[];
extern void Collision_Set_80071EA4(s32, Entry *, Actor *);

void func_8013EF98(Actor *actor, s32 idx) {
    Entry *e;

    e = &D_80143780[idx];
    e->unk00 = actor->unk24;
    e->unk04 = actor->unk28;
    e->unk08 = actor->unk2C;
    e->unk26 = -0x4000;
    e->unk20 = 0x96;
    e->unk24 = 0;
    e->unk22 = 0xFA;
    actor->unkB4 = e;
    Collision_Set_80071EA4(4, e, actor);
}
