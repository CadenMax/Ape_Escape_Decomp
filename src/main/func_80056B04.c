#include "ctx.h"

typedef struct Entity56B04 {
    u8 unk00[0x1C];
    u8 unk1C[0x08];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x2C];
    s16 unk5C;
    u8 unk5E[0x21];
    s8 unk7F;
    s8 unk80;
    s8 unk81;
    u8 unk82[0x18];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    u8 unkA0[0x2A];
    s8 unkCA;
    u8 unkCB[0x15];
    u32 unkE0;
} Entity56B04;

typedef struct Vec56B04 {
    s32 x;
    s32 y;
    s32 z;
} Vec56B04;

extern void Collision_Set_80071EA4(s32, void *, s32);
extern void func_8007CDE8(void *);

void func_80056B04(Entity56B04 *arg0, Vec56B04 *arg1, s16 arg2) {
    arg0->unkE0 |= 0x10;
    if (arg1 != 0) {
        arg0->unk24 = arg1->x;
        arg0->unk28 = arg1->y;
        arg0->unk2C = arg1->z;
    } else {
        arg0->unk24 = arg0->unk9A;
        arg0->unk28 = arg0->unk9C;
        arg0->unk2C = arg0->unk9E;
    }
    arg0->unk80 = 1;
    arg0->unk81 = 1;
    arg0->unkCA = arg2;
    arg0->unkE0 &= ~8;
    arg0->unk5C = 0;
    arg0->unk7F = 0;
    arg0->unkE0 &= ~2;
    if ((arg0->unkE0 >> 14) & 1) {
        Collision_Set_80071EA4(4, &arg0->unk24, (s32) arg0);
        if ((arg0->unkE0 >> 27) & 1) {
            func_8007CDE8(&arg0->unk1C);
        }
    }
}
