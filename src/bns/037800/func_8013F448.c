#include "ctx.h"

typedef struct ObjA {
    char pad0[0x24];
    u16 unk24;
    char pad26[0x28 - 0x26];
    u16 unk28;
    char pad2A[0x2C - 0x2A];
    u16 unk2C;
    char pad2E[0x44 - 0x2E];
    u16 unk44;
    char pad46[0x8F - 0x46];
    u8 unk8F;
} ObjA;

typedef struct ObjB {
    char pad0[0x5C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    u16 *unk88;
} ObjB;

extern s32 D_80143164;

extern void func_80058240(ObjA *, s16, s16, s16, s16, s32, s32);
extern void func_8013EEB8(ObjA *);
extern void func_8013F1F8(ObjA *, ObjB *);

void func_8013F448(ObjA *arg0, ObjB *arg1, s32 arg2, s32 arg3) {
    s32 temp;
    SVECTOR sp20;

    temp = arg1->unk5C - arg1->unk88[arg1->unk7F * 2];
    if (D_80143164 == arg0->unk8F) {
        if (temp >= arg2 && arg3 >= temp) {
            sp20.vx = arg0->unk24;
            sp20.vy = arg0->unk28 - 0x12C;
            sp20.vz = arg0->unk2C;
            func_80058240(arg0, arg0->unk44 + 0x64, sp20.vx, sp20.vy, sp20.vz, 1, 0x203);
        }
        if (arg1->unk80 == 8) {
            if (temp == 0x1B || temp == 0x2A || temp == 0x3B || temp == 0x4A) {
                func_8013EEB8(arg0);
            }
        }
        func_8013F1F8(arg0, arg1);
    }
}
