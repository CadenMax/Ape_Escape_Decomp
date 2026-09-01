#include "ctx.h"

typedef struct Entity {
    char pad00[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x10];
    s16 unk5C;
    char pad5E[0x21];
    s8 unk7F;
    s8 unk80;
    char pad81[0x7];
    u16 *unk88;
    u16 unk8C;
    s8 unk8E;
    s8 unk8F;
    char pad90[0x10];
    s16 unkA0;
    char padA2[0x6];
    s16 unkA8;
    char padAA[0x6];
    s16 unkB0;
    char padB2[0x16];
    s8 unkC8;
    char padC9[0x17];
    s32 unkE0;
} Entity;

extern void func_80058658(Entity *, s32);
extern void func_8005868C(Entity *, s32);
extern void func_8013F904(void);
extern void func_8013F8A4(Entity *);

void func_80140214(Entity *arg0) {
    arg0->unkA0 = 0x12C;
    arg0->unkB0 = 0x16;
    arg0->unkC8 = 0x1B;
    arg0->unk48 = 0x400;
    arg0->unk4A = -0x3EFF;
    arg0->unk46 = 0x12C;
    arg0->unk44 = 0x10E;
    arg0->unkE0 |= 0x10000;
    arg0->unkA8 = 0;
    arg0->unkE0 |= 0x200;
    arg0->unk8F = 0;
    arg0->unkE0 &= ~0x40;
    arg0->unk8E = 1;
    if (arg0->unk8C != 0) {
        func_80058658(arg0, 0);
        func_8005868C(arg0, 1);
    }
    func_8013F904();
    arg0->unk80 = 1;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    func_8013F8A4(arg0);
}
