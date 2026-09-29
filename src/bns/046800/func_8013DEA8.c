#include "ctx.h"

typedef struct SubEntry {
    u16 unk0;
    u16 unk2;
} SubEntry;

typedef struct Entity {
    char pad0[0x5C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[0x88 - 0x80];
    SubEntry *unk88;
} Entity;

extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013DEA8(Entity *arg0) {
    s32 temp;
    s32 var_a1;

    temp = arg0->unk5C - arg0->unk88[arg0->unk7F].unk0;
    if (temp == 0x14) {
        var_a1 = 0xB4;
        Obj_PlaySE_80055424(arg0, var_a1);
        return;
    }
    var_a1 = 0x69;
    if (temp == 0x19) {
        Obj_PlaySE_80055424(arg0, var_a1);
    }
}
