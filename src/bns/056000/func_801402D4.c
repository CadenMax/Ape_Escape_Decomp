#include "ctx.h"

typedef struct {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 pad83[0x5];
    u16 *unk88;
    u8 pad8C[0x3];
    u8 unk8F;
    u8 pad90[0x6];
    s16 unk96;
    u8 pad98[0x48];
    u32 unkE0;
} Obj;

void func_801402D4(Obj *obj) {
    if (obj->unk81 == 0) {
        obj->unkE0 &= ~0x200000;
    } else if (obj->unk96 >= 0x39) {
        obj->unk82 = 0;
        obj->unk8F = 0;
        obj->unk7F = 0;
        obj->unkE0 &= ~0x100000;
        obj->unk5C = *obj->unk88;
        obj->unk80 = 5;
    }
}
