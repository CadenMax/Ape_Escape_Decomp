#include "ctx.h"

typedef struct {
    u16 start;
    u16 end;
} AnimRange;

typedef struct Entity {
    u8 pad_00[0x24];
    s32 unk24;
    s32 unk28;
    u8 pad_2C[0x44 - 0x2C];
    s16 unk44;
    u8 pad_46[0x5C - 0x46];
    u16 unk5C;
    u8 pad_5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 pad_81[0x88 - 0x81];
    AnimRange *unk88;
    u8 pad_8C[0x8F - 0x8C];
    u8 unk8F;
    u8 pad_90[0x9A - 0x90];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    u8 pad_A2[0xC8 - 0xA2];
    u8 unkC8;
    u8 unkC9;
    u8 pad_CA[0xD0 - 0xCA];
    s32 unkD0;
    u8 pad_D4[0xE0 - 0xD4];
    u32 unkE0;
} Entity;

extern void func_8013F3D0(Entity *);
extern void func_8013EDA0(Entity *);
extern void func_80058154(Entity *, s16);
extern s32 func_80056C78(Entity *, s32, s32, s32);
extern void func_8001F624(void *, s16, s16, s32);
extern s32 Obj_Countdown_800558AC(Entity *, s32);
extern s32 func_8005656C(Entity *, s16, s32, s16, s32);
extern void func_8013F2DC(Entity *);
extern void func_80051DEC(Entity *);
extern void func_8005698C(Entity *);
extern s32 func_8013F4A8(Entity *);
extern void func_8013F36C(Entity *);
extern void func_8013F220(Entity *);
extern void func_80051E54(Entity *);
extern void func_8013F24C(Entity *);

void func_8013F504(Entity *arg0) {
    s32 temp_s1;
    s32 idx;

    if (!((arg0->unkE0 >> 3) & 1)) {
        func_8013F3D0(arg0);
        arg0->unkA0 = 0x64;
        arg0->unkC8 = 0;
        arg0->unkC9 = 0;
        arg0->unkE0 = arg0->unkE0 & ~1;
        func_8013EDA0(arg0);
        arg0->unkE0 = arg0->unkE0 | 8;
    }
    func_80058154(arg0, arg0->unk44);
    temp_s1 = arg0->unk80;
    switch (temp_s1) {
    case 1:
        arg0->unkC8 = 0;
        func_8001F624(&arg0->unk24, (s16) func_80056C78(arg0, 0, 0, 0), arg0->unkA0, arg0->unkD0);
        if ((Obj_Countdown_800558AC(arg0, -1) == 0) &&
            (func_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, 0x5DC) == 0)) {
            func_8013F2DC(arg0);
            arg0->unkC8 = 0xE;
            func_80051DEC(arg0);
        }
        break;
    case 3:
        func_8005698C(arg0);
        idx = arg0->unk7F;
        if (arg0->unk5C >= arg0->unk88[idx].end) {
            if (idx == 1) {
                arg0->unk7F = 4;
                arg0->unk5C = arg0->unk88[4].start;
            } else {
                arg0->unk80 = 4;
                arg0->unk7F = temp_s1;
                arg0->unk5C = arg0->unk88[3].start;
                arg0->unk8F = 0;
            }
        }
        break;
    case 4:
        if (func_8013F4A8(arg0) == 0) {
            if (arg0->unk5C == arg0->unk88[arg0->unk7F].start + 0x14) {
                func_8013F36C(arg0);
            }
            if (arg0->unk8F >= 3) {
                arg0->unk80 = 6;
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88[0].start;
                func_8013F220(arg0);
            }
        }
        break;
    case 6:
        func_80051E54(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].end) {
            arg0->unk80 = 1;
            arg0->unk7F = 1;
            arg0->unk5C = arg0->unk88[1].start;
            func_8013F220(arg0);
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
        break;
    }
    func_8013F24C(arg0);
}
