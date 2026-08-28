#include "ctx.h"

typedef struct Entity {
    char pad0[0x5C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[0x88 - 0x80];
    u16 *unk88;
    char pad8C[0xCD - 0x8C];
    u8 unkCD;
    u8 unkCE;
    char padCF[0xE0 - 0xCF];
    u32 unkE0;
} Entity;

extern s32 func_80052660(void);
extern void func_80052600(Entity *);
extern void func_80052884(Entity *);

void func_800529C0(Entity *arg0) {
    if (((arg0->unkE0 >> 12) & 1) && (func_80052660() == 1)) {
        arg0->unkCE = arg0->unk7F;
        arg0->unk7F = arg0->unkCD;
        arg0->unk5C = arg0->unk88[arg0->unk7F * 2];
        func_80052600(arg0);
        func_80052884(arg0);
    }
}
