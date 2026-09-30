#include "ctx.h"

typedef struct UnkStruct8004F458 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} UnkStruct8004F458;

typedef struct UnkStruct8004F458B {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} UnkStruct8004F458B;

extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);

s32 Ground_RingObjHeight_8004F458(UnkStruct8004F458 *arg0, UnkStruct8004F458B *arg1, s32 *arg2) {
    s32 range;
    s32 half;
    s32 temp;
    s16 base;

    *arg2 = 0;
    range = (arg0->unk6 * 75) / 1000;
    if (range < 0x40) {
        range = 0x40;
    }
    temp = Vec_Length_80046638(arg0->unk0 - arg1->unk0, 0, arg0->unk4 - arg1->unk8);
    base = arg0->unk6;
    half = range / 2;
    if ((base - half) >= temp || temp >= (base + half)) {
        return 0;
    }
    *arg2 = arg0->unk8;
    return 1;
}
