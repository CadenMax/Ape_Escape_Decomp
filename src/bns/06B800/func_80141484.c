#include "ctx.h"

typedef struct Sub80141484 {
    u8 pad0[8];
    u16 unk8;
} Sub80141484;

typedef struct Obj80141484 {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 pad81[0x88 - 0x81];
    Sub80141484 *unk88;
    u8 pad8C[0xE0 - 0x8C];
    s32 unkE0;
} Obj80141484;

extern void Obj_PlaySE_80055424(Obj80141484 *, s32);

void func_80141484(Obj80141484 *obj) {
    obj->unk80 = 2;
    obj->unk7F = 2;
    obj->unk5C = obj->unk88->unk8;
    Obj_PlaySE_80055424(obj, 0x62);
    obj->unkE0 &= ~1;
}
