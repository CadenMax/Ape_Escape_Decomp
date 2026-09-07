#include "ctx.h"

typedef struct Ent {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x80 - 0x2C];
    u8 unk80;
    char pad81[0x8E - 0x81];
    u8 unk8E;
    u8 unk8F;
    char pad90[0x94 - 0x90];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[2];
    s16 unk9C;
    char pad9E[0xE0 - 0x9E];
    s32 unkE0;
} Ent;

extern void func_80058658(Ent *, s32);
extern u16 D_800AE9D0;

void func_80140590(Ent *ent) {
    u16 temp;
    s32 val;

    ent->unk80 = 1;
    ent->unk98 = 0;
    ent->unk96 = 0;
    ent->unk94 = 0;
    func_80058658(ent, 0);
    ent->unk9C = (u16) ent->unk28;
    temp = (D_800AE9D0 * 5) + 1;
    D_800AE9D0 = temp;
    val = ent->unk28 - 0xBB8;
    ent->unk8F = 0;
    ent->unk8E = 1;
    ent->unk28 = val - ((temp >> 6) & 0x3FC);
    ent->unkE0 = ent->unkE0 & ~0x40;
}
