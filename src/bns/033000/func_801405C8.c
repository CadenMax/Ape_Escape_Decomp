#include "ctx.h"

typedef struct Entity {
    char unk00[0x50];
    u32 unk50;
    char unk54[0x5C - 0x54];
    s16 unk5C;
    char unk5E[0x7F - 0x5E];
    u8 unk7F;
    char unk80[0x88 - 0x80];
    u16 *unk88;
    char unk8C[0xCD - 0x8C];
    u8 unkCD;
    u8 unkCE;
    char unkCF[0xE0 - 0xCF];
    u32 unkE0;
} Entity;

extern void func_800573C0(Entity *, int, int, int);
extern void func_80052600(Entity *);
extern void func_80052884(Entity *);

void func_801405C8(Entity *arg0) {
    if ((arg0->unk50 >> 0x1C) == 0xB && !((arg0->unkE0 >> 1) & 1)) {
        arg0->unkCE = arg0->unk7F;
        arg0->unk7F = arg0->unkCD;
        arg0->unk5C = arg0->unk88[arg0->unk7F * 2];
        func_800573C0(arg0, 0, 0, 0);
        func_80052600(arg0);
        func_80052884(arg0);
    }
}
