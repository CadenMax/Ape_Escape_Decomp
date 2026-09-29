#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    char pad2E[0x48 - 0x2E];
    s16 unk48;
    s16 unk4A;
    char pad4C[0x50 - 0x4C];
    u32 unk50;
    char pad54[0x80 - 0x54];
    u8 unk80;
    char pad81[0xB4 - 0x81];
    s32 unkB4;
    char padB8[0xE0 - 0xB8];
    u8 unkE0;
} Entity;

extern s32 func_8005830C(Entity *, s32);
extern void func_8013D168(Entity *);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_8005746C(Entity *, s32, s32, s32);
extern void func_80052600(Entity *);
extern void func_80052884(Entity *);

void func_8013D1BC(Entity *arg0) {
    s32 temp;

    if (arg0->unk80 == 6) {
        return;
    }
    if (func_8005830C(arg0, 0) == 6) {
        func_8013D168(arg0);
    }
    temp = arg0->unk80;
    if (temp != 0) {
        if (temp >= 3) {
            if (temp >= 6) {
                goto normal;
            }
            goto other;
        } else {
            arg0->unkB4 = func_80058240(arg0, 0x64, arg0->unk24, arg0->unk28, arg0->unk2C, arg0->unk48, arg0->unk4A);
        }
    }
normal:
    if ((arg0->unk50 >> 28) == 0xB) {
        Obj_PlaySE_80055424(arg0, 0x67);
        func_8005746C(arg0, 0, 0, 0);
        func_8013D168(arg0);
    }
    return;
other:
    if (((arg0->unk50 >> 28) == 0xB) && ((arg0->unkE0 >> 7) == 0)) {
        func_80052600(arg0);
        func_80052884(arg0);
    }
}
