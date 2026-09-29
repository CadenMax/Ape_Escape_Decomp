#include "ctx.h"

typedef struct Unk88 {
    u16 unk0;
    u16 unk2;
} Unk88;

typedef struct Entity {
    char pad0[0x44];
    s16 unk44;
    char pad46[0x5C - 0x46];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Unk88 *unk88;
    char pad8C[0x9A - 0x8C];
    s16 unk9A;
    char pad9C[0x9E - 0x9C];
    s16 unk9E;
    char padA0[0xE0 - 0xA0];
    u32 unkE0;
} Entity;

extern void func_8013D274(void);
extern void func_80058154(Entity *, s16);
extern void func_8013D0EC(Entity *);
extern s32 Player_WithinXZ_80057114(s16, s16, s32);
extern void func_8013D080(Entity *, s32);

void func_8013D300(Entity *arg0) {
    u8 t;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        func_8013D274();
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    func_8013D0EC(arg0);
    switch (arg0->unk80) {
    case 1:
        if (arg0->unk7F == 0) {
            if (Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, 0x400) == 0) {
                func_8013D080(arg0, 1);
            }
        }
        break;
    case 2:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 1;
            t = arg0->unk7F;
            if (t == 5 || t == 7 || t == 6) {
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88[0].unk0;
            } else {
                arg0->unk7F = 2;
                arg0->unk5C = arg0->unk88[2].unk0;
            }
        }
        break;
    }
}
