#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x44 - 0x30];
    s16 unk44;
    u16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    s16 unk5C;
    char pad5E[0x7E - 0x5E];
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    u16 *unk88;
    char pad8C[0x94 - 0x8C];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char padA0[0xA4 - 0xA0];
    s16 unkA4;
    char padA6[0xB4 - 0xA6];
    s32 unkB4;
    char padB8[0xE0 - 0xB8];
    u32 unkE0;
} Entity;

extern s32 func_8013FBD4(void);
extern void func_80051EB8(Entity *, s32);
extern void func_8013FA08(Entity *);
extern void func_80058154(Entity *, s16);
extern void func_8013FCE4(Entity *);
extern void func_8013FD80(Entity *);
extern s32 func_8005656C(Entity *, s32, s32, s32, s32);
extern void func_80055C20(Entity *, s32);
extern void func_80055DE0(Entity *, s32, s32);
extern void func_80055480(Entity *);
extern s32 func_8005830C(Entity *, s32);
extern void func_8013FD44(Entity *);
extern s32 Obj_Countdown_800558AC(Entity *, s32);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);
extern void func_80056148(Entity *, s32);
extern s32 func_800572EC(Entity *);
extern void func_8013FDE0(Entity *);

void func_8013FE8C(Entity *arg0) {
    u8 temp_v1;

    if (!((arg0->unkE0 >> 3) & 1)) {
        if (func_8013FBD4() != 0) {
            func_80051EB8(arg0, 0);
            return;
        }
        func_8013FA08(arg0);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if ((arg0->unkE0 >> 0x14) & 1) {
        func_8013FCE4(arg0);
        arg0->unkE0 &= 0xFFEFFFFF;
    }
    func_8013FD80(arg0);
    temp_v1 = arg0->unk80;
    switch (temp_v1) {
    case 1:
        if (func_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, arg0->unkA4) == 0) {
            func_80055C20(arg0, 0xE);
        } else {
            func_80055DE0(arg0, 0xE, 0);
        }
        func_80055480(arg0);
        if (func_8005830C(arg0, 0) == 6) {
            if (arg0->unk7E == 0x69) {
                func_8013FD44(arg0);
            } else {
                arg0->unk80 = 3;
                Obj_Countdown_800558AC(arg0, 0x3C);
            }
        } else {
            arg0->unkB4 = func_80058240(arg0, (s16) (arg0->unk44 + 0x32), (s16) arg0->unk24,
                                        (s16) (arg0->unk28 - ((s16) arg0->unk46 >> 1)),
                                        (s16) arg0->unk2C, arg0->unk48, arg0->unk4A);
        }
        break;
    case 3:
        func_80056148(arg0, 0xE);
        func_80055480(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 1;
        }
        break;
    case 2:
        if (func_800572EC(arg0) != 0) {
            arg0->unk98 = 0;
            arg0->unk96 = 0;
            arg0->unk94 = 0;
            arg0->unk80 = 1;
            arg0->unk7F = 0;
            arg0->unk5C = *arg0->unk88;
        }
        break;
    }
    func_8013FDE0(arg0);
}
