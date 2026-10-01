#include "ctx.h"

typedef struct UnkStruct800722EC {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s32 unk2C;
    s32 unk30;
} UnkStruct800722EC;

s32 Collision_ClearShape_800722EC(UnkStruct800722EC *shape) {
    shape->unk0 = 0;
    shape->unk4 = 0;
    shape->unk8 = 0;
    shape->unkC = 0;
    shape->unk10 = 0;
    shape->unk14 = 0;
    shape->unk20 = 0;
    shape->unk22 = 0;
    shape->unk24 = 0;
    shape->unk26 = 0;
    shape->unk2A = 0;
    shape->unk2C = 0;
    shape->unk30 = 0;
    shape->unk1C = 0;
    shape->unk1A = 0;
    shape->unk18 = 0;
    return 0;
}
