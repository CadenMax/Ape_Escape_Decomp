#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Actor8013EF94 {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 pad80[8];
    AnimEntry *unk88;
} Actor8013EF94;

extern void func_80052058(Actor8013EF94 *, s32);

void func_8013EF94(Actor8013EF94 *arg0) {
    s32 temp_v1;
    s32 temp_a1;

    temp_a1 = arg0->unk88[arg0->unk7F].unk2;
    temp_v1 = arg0->unk5C;
    if (temp_v1 == temp_a1 - 0xA) {
        func_80052058(arg0, 0xB1);
    } else if (temp_v1 == temp_a1 - 8) {
        func_80052058(arg0, 0x18);
    } else if (temp_v1 == temp_a1 - 2) {
        func_80052058(arg0, 0xB3);
    }
}
