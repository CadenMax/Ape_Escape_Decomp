#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s16 unk24;
    s16 unk26;
    u16 unk28;
    s16 unk2A;
    s16 unk2C;
    char unk2E[0x80 - 0x2E];
    u8 unk80;
    char unk81[0x8F - 0x81];
    u8 unk8F;
    char unk90[0xB0 - 0x90];
    s16 unkB0;
    s16 unkB2;
    s32 unkB4;
    char unkB8[0xC9 - 0xB8];
    u8 unkC9;
} Entity;

extern void func_80051DEC(void);
extern s32 func_8005830C(Entity *, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80051E54(Entity *);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);

void func_8013EAD4(Entity *arg0) {
    u8 temp;

    temp = arg0->unk8F;
    if (temp != 0) {
        arg0->unk8F = temp - 1;
        if (arg0->unk8F == 0) {
            func_80051DEC();
        }
        return;
    }
    if (func_8005830C(arg0, 0) == 6) {
        Obj_PlaySE_80055424(arg0, 0x1C);
        arg0->unk8F = 0x1E;
        arg0->unk80 = 7;
        arg0->unkB0 = 0x38;
        arg0->unkC9 = 0x14;
        func_80051E54(arg0);
        return;
    }
    if ((u32) (arg0->unk80 - 6) < 2U) {
        arg0->unkB4 = func_80058240(arg0, 0x10E, arg0->unk24, (s16) (arg0->unk28 - 0xA0), arg0->unk2C, 1, 0x203);
    }
}
