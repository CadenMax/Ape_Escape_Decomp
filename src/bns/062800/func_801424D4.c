#include "ctx.h"

typedef struct Anim88 {
    u16 unk0;
    u16 unk2;
} Anim88;

typedef struct Entity801424D4 {
    u8 pad00[0x28];
    s32 unk28;
    u8 pad2C[0x44 - 0x2C];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x5C - 0x4C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    Anim88 *unk88;
    u8 pad8C[0x9C - 0x8C];
    s16 unk9C;
    u8 pad9E[0xA0 - 0x9E];
    s16 unkA0;
    u8 padA2[0xB0 - 0xA2];
    s16 unkB0;
    u8 padB2[0xC9 - 0xB2];
    u8 unkC9;
    u8 padCA[0xCD - 0xCA];
    u8 unkCD;
    u8 padCE[0xDC - 0xCE];
    u8 unkDC;
    u8 padDD[0xE0 - 0xDD];
    u32 flagsA : 3;
    u32 flagsB : 1;
    u32 flagsC : 18;
    u32 flagsD : 2;
    u32 flagsE : 8;
} Entity801424D4;

extern void func_80058154(Entity801424D4 *, s16);
extern void func_8014246C(Entity801424D4 *);
extern void func_80142418(Entity801424D4 *);
extern void func_801422E8(Entity801424D4 *);
extern void func_80142218(Entity801424D4 *);
extern void func_80054240(Entity801424D4 *);

void func_801424D4(Entity801424D4 *arg0) {
    s32 temp_s1;
    s32 temp_a0;
    s32 temp_v0;
    s16 temp;

    if (!arg0->flagsB) {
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
        arg0->unk28 = temp;
        arg0->flagsD = 2;
        arg0->unk5C = arg0->unk88->unk0;
        arg0->flagsB = 1;
    }
    func_80058154(arg0, arg0->unk44);
    func_8014246C(arg0);
    temp_s1 = arg0->unk80;
    switch (temp_s1) {
    case 1:
        if (arg0->unkC9 == 0) {
            func_80142418(arg0);
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            temp_v0 = arg0->unkC9;
            if (temp_v0 != 0) {
                arg0->unkC9 = temp_v0 - 1;
            }
        }
        break;
    case 2:
        func_801422E8(arg0);
        temp_a0 = arg0->unk7F;
        if (arg0->unk5C >= arg0->unk88[temp_a0].unk2) {
            if (temp_a0 == temp_s1) {
                arg0->unk80 = 1;
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88->unk0;
                arg0->unkC9 = 5;
            } else {
                arg0->unk7F = temp_s1;
                arg0->unk5C = arg0->unk88[2].unk0;
            }
        }
        break;
    }
    func_80142218(arg0);
    func_80054240(arg0);
}
