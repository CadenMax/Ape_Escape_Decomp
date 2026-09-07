#include "ctx.h"

typedef struct Actor {
    s8 pad0[0x24];
    s16 unk24;
    s8 pad26[2];
    s16 unk28;
    s8 pad2A[2];
    s16 unk2C;
    s8 pad2E[0x60 - 0x2E];
    s16 unk60;
    s8 pad62[2];
    s16 unk64;
    s8 pad66[0x8F - 0x66];
    u8 unk8F;
    s8 pad90[0xB4 - 0x90];
    s32 unkB4;
} Actor;

extern s32 func_8005830C(Actor *, s32);
extern s32 func_8005815C(Actor *, s32, s16, s16, s16, s32, s32);

void func_8013D430(Actor *obj) {
    u8 temp;

    temp = obj->unk8F;
    if (temp != 0) {
        obj->unk8F = temp - 1;
        return;
    }
    if (func_8005830C(obj, 0) == 6) {
        obj->unk8F = 0xA;
        return;
    }
    obj->unkB4 = func_8005815C(obj, 0xC8,
                               obj->unk24 + ((obj->unk60 * 175) >> 11),
                               obj->unk28 - 0xFA,
                               obj->unk2C + ((obj->unk64 * 175) >> 11),
                               0, 0x101);
}
