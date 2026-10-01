#include "ctx.h"
#include "zako.h"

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

extern Entry D_80143780_bodyBoxes[];
extern void Collision_Set_80071EA4(s32, Entry *, Zako *);

void DextersIsland_AddBodyBox_8013EF98(Zako *actor, s32 idx) {
    Entry *e;

    e = &D_80143780_bodyBoxes[idx];
    e->unk00 = actor->posX;
    e->unk04 = actor->posY;
    e->unk08 = actor->posZ;
    e->unk26 = -0x4000;
    e->unk20 = 0x96;
    e->unk24 = 0;
    e->unk22 = 0xFA;
    actor->hit[0] = (s32)e;
    Collision_Set_80071EA4(4, e, actor);
}
