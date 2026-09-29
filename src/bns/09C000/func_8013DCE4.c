#include "ctx.h"

typedef struct AnimFrame {
    u16 unk0;
    u16 unk2;
} AnimFrame;

typedef struct Entity {
    u8 pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x44 - 0x30];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x5C - 0x4C];
    u16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x7F - 0x66];
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    AnimFrame *unk88;
    u16 unk8C;
    u8 pad8E[0xA0 - 0x8E];
    s16 unkA0;
    u8 padA2[0xCB - 0xA2];
    s8 unkCB;
    u8 padCC[0xCF - 0xCC];
    u8 unkCF;
    u8 padD0[0xE0 - 0xD0];
    u32 unkE0;
} Entity;

extern void func_80058658(Entity *, s32);
extern void func_8005868C(Entity *, s32);
extern void func_80058154(Entity *, s32);
extern void func_80056BE4(s32, s32 *, s32);
extern void func_80056E70(Entity *, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013DCE4(Entity *arg0) {
    s32 sp10[3];
    s32 temp;

    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unk48 = 0;
        arg0->unk4A = -0x3EFF;
        arg0->unkA0 = 0;
        if (arg0->unk8C != 0) {
            func_80058658(arg0, 0);
            func_8005868C(arg0, 1);
        }
        arg0->unk7F = 2;
        arg0->unk5C = arg0->unk88[2].unk0;
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);

    switch (arg0->unkCF) {
    case 1:
        if (arg0->unk80 == 1) {
            sp10[0] = arg0->unk24 + ((arg0->unk60 * 25) >> 9);
            sp10[1] = arg0->unk28 - 0x190;
            sp10[2] = arg0->unk2C + ((arg0->unk64 * 25) >> 9);
            func_80056BE4(0x6F, sp10, arg0->unkCB);
        }
        func_80056E70(arg0, 2, 4);
        Obj_PlaySE_80055424(arg0, 0x77);
        break;
    case 3:
        if (arg0->unk80 != 1) {
            func_80056E70(arg0, 2, 3);
        }
        break;
    }

    arg0->unkCF = 0;
    if (arg0->unk80 == 2) {
        temp = arg0->unk7F;
        if (arg0->unk5C >= arg0->unk88[temp].unk2) {
            switch (temp) {
            case 1:
            case 3:
                arg0->unk80 = 1;
                arg0->unk7F = 2;
                arg0->unk5C = arg0->unk88[2].unk0;
                break;
            case 4:
                arg0->unk7F = 1;
                arg0->unk5C = arg0->unk88[1].unk0;
                break;
            }
        }
    }
}
