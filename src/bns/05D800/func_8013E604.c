#include "ctx.h"

typedef struct Entity {
    u8 pad00[0x24];
    s32 unk24;
    u8 pad28[0x4];
    s32 unk2C;
    u8 pad30[0x6A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    u8 padA0[0x6];
    s16 unkA6;
} Entity;

typedef struct UnkStruct800EC2A0 {
    u8 pad00[0x28];
    s32 unk28;
    s32 unk2C;
} UnkStruct800EC2A0;

extern UnkStruct800EC2A0 D_800EC2A0_player;

extern s32 func_80056E9C(s32, s32, s32);
extern s16 func_80056C78(Entity *, s32, s32, s32);
extern void func_8013E5C4(Entity *);

s32 func_8013E604(Entity *arg0) {
    UnkStruct800EC2A0 *p;

    if (func_80056E9C(arg0->unk24 - arg0->unk9A, arg0->unk2C - arg0->unk9E, arg0->unkA6 + 0x400) != 0) {
        p = &D_800EC2A0_player;
        if (func_80056C78(arg0, 0, 0, 0) >= p->unk28) {
            if (arg0->unk9C < p->unk28) {
                return 0;
            }
        }
    }
    func_8013E5C4(arg0);
    return 1;
}
