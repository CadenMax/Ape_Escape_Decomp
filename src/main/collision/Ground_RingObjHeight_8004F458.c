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

s32 Ground_RingObjHeight_8004F458(UnkStruct8004F458 *obj, UnkStruct8004F458B *pos, s32 *height) {
    s32 range;
    s32 half;
    s32 dist;
    s16 base;

    *height = 0;
    range = (obj->unk6 * 75) / 1000;
    if (range < 0x40) {
        range = 0x40;
    }
    dist = Vec_Length_80046638(obj->unk0 - pos->unk0, 0, obj->unk4 - pos->unk8);
    base = obj->unk6;
    half = range / 2;
    if ((base - half) >= dist || dist >= (base + half)) {
        return 0;
    }
    *height = obj->unk8;
    return 1;
}
