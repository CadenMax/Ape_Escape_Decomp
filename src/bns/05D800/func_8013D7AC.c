#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct EntityFlags {
    u32 b0 : 3;
    u32 b3 : 1;
    u32 b4 : 18;
    u32 b22 : 2;
    u32 b24 : 8;
} EntityFlags;

typedef struct Entity8013D7AC {
    char pad00[0x28];
    s32 unk28;
    char pad2C[0x44 - 0x2C];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    AnimEntry *unk88;
    char pad8C[0x9C - 0x8C];
    u16 unk9C;
    char pad9E[0xA0 - 0x9E];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xC9 - 0xB2];
    u8 unkC9;
    char padCA[0xCD - 0xCA];
    u8 unkCD;
    char padCE[0xDC - 0xCE];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    EntityFlags unkE0;
} Entity8013D7AC;

extern void func_80058154(Entity8013D7AC *, s16);
extern void func_8013D744(Entity8013D7AC *);
extern void func_8013D6F0(Entity8013D7AC *);
extern void func_8013D5C0(Entity8013D7AC *);
extern void func_8013D4F0(Entity8013D7AC *);
extern void func_80054240(Entity8013D7AC *);

void func_8013D7AC(Entity8013D7AC *arg0) {
    u16 temp;
    int state;
    int frame;

    if (arg0->unkE0.b3 == 0) {
        arg0->unkA0 = 0x32;
        arg0->unkB0 = 0x5B;
        arg0->unk44 = 0x3C;
        arg0->unk48 = 0x201;
        arg0->unk4A = -0x7DFE;
        arg0->unk46 = 0x64;
        arg0->unkCD = 3;
        arg0->unkDC = 5;
        arg0->unkC9 = 0;
        arg0->unk7F = 0;
        temp = arg0->unk9C - 0xC8;
        arg0->unk9C = temp;
        arg0->unk28 = (s16) temp;
        arg0->unkE0.b22 = 2;
        arg0->unk5C = arg0->unk88[0].unk0;
        arg0->unkE0.b3 = 1;
    }
    func_80058154(arg0, arg0->unk44);
    func_8013D744(arg0);
    state = arg0->unk80;
    switch (state) {
    case 1:
        if (arg0->unkC9 == 0) {
            func_8013D6F0(arg0);
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            if (arg0->unkC9 != 0) {
                arg0->unkC9 = arg0->unkC9 - 1;
            }
        }
        break;
    case 2:
        func_8013D5C0(arg0);
        frame = arg0->unk7F;
        if (arg0->unk5C >= arg0->unk88[frame].unk2) {
            if (frame == state) {
                arg0->unk80 = 1;
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88[0].unk0;
                arg0->unkC9 = 5;
            } else {
                arg0->unk7F = state;
                arg0->unk5C = arg0->unk88[2].unk0;
            }
        }
        break;
    }
    func_8013D4F0(arg0);
    func_80054240(arg0);
}
