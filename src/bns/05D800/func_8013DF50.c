#include "ctx.h"

typedef struct Unk88 {
    u8 pad0[0xC];
    u16 unkC;
} Unk88;

typedef struct Entity {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    Unk88 *unk88;
    u16 unk8C;
    u8 unk8E;
    u8 pad8F[0xE0 - 0x8F];
    u32 unkE0;
} Entity;

extern s16 func_80058420(Entity *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Entity *);

void func_8013DF50(Entity *arg0) {
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_v0;

    if (func_80058420(arg0, arg0->unk8E, 1, 0x32) != 0) {
        if ((arg0->unkE0 >> 6) & 1) {
            temp_v0 = arg0->unk8E;
            if ((temp_v0 & 0xFF) == 0) {
                arg0->unk8E = temp_v0 + 1;
                arg0->unk80 = 4;
                arg0->unk7F = 3;
                arg0->unkE0 &= ~0x40;
                arg0->unk5C = arg0->unk88->unkC;
                return;
            }
            var_v0 = temp_v0 - 1;
            goto block_7;
        }
        temp_a0 = arg0->unk8C;
        temp_v1 = arg0->unk8E;
        if (temp_v1 == temp_a0 - 1) {
            arg0->unk8E = temp_a0 - 2;
            arg0->unk80 = 4;
            arg0->unk7F = 3;
            arg0->unkE0 |= 0x40;
            arg0->unk5C = arg0->unk88->unkC;
            return;
        }
        var_v0 = temp_v1 + 1;
block_7:
        arg0->unk8E = var_v0;
    }
    Obj_ApplyVelocity_80055510(arg0);
}
