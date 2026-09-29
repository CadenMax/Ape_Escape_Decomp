#include "ctx.h"

typedef struct Entity {
    char pad00[0x44];
    s16 unk44;
    char pad46[0x5C - 0x46];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    u16 *unk88;
    char pad8C[0x8F - 0x8C];
    s8 unk8F;
    char pad90[0x9A - 0x90];
    s16 unk9A;
    char pad9C[0x9E - 0x9C];
    s16 unk9E;
    s16 unkA0;
    char padA2[0xA6 - 0xA2];
    s16 unkA6;
    u16 unkA8;
    char padAA[0xB0 - 0xAA];
    s16 unkB0;
    char padB2[0xE0 - 0xB2];
    u32 unkE0;
} Entity;

typedef struct UnkE7890 {
    char pad00[0x1A];
    s8 unk1A;
    char pad1B[1];
    s8 unk1C;
} UnkE7890;

extern UnkE7890 D_800E7890_zakoCtl;

extern void func_80058154(Entity *, s16);
extern void func_80056258(Entity *, s16, s16, s16, s32);
extern s32 func_80057014(Entity *, s32);
extern s32 func_80056DE4(Entity *, s32, s16, s16);

void func_8013FF2C(Entity *arg0) {
    if (((arg0->unkE0 >> 3) & 1) == 0) {
        arg0->unkA0 = 0x32;
        arg0->unkB0 = 0x5B;
        arg0->unkA8 = 0;
        arg0->unk8F = 0;
        arg0->unk7F = 0;
        arg0->unkE0 |= 0x10000;
        arg0->unk5C = *arg0->unk88;
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    func_80056258(arg0, arg0->unk9A, arg0->unk9E, arg0->unkA6, ((s32) (s16) arg0->unkA8 >> 3) + 4);
    switch (arg0->unk80) {
    case 1:
        if (func_80057014(arg0, 0x15E) != 0) {
            arg0->unk80 = 2;
        }
        break;
    case 2:
        if (func_80056DE4(arg0, 0x14, (s16) (D_800E7890_zakoCtl.unk1A + 0x50), (s16) (-6 - D_800E7890_zakoCtl.unk1C)) != 0) {
            arg0->unkA8 = 0;
            arg0->unk80 = 1;
        }
        break;
    }
}
