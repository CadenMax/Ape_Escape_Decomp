#include "ctx.h"

typedef struct Unk8013D98C {
    char unk00[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
} Unk8013D98C;

extern void func_80058240(Unk8013D98C *, s32, s32, s32, s32, s32, s32);

void func_8013D98C(Unk8013D98C *arg0) {
    func_80058240(arg0, 0x12C, arg0->unk24, (s16)(arg0->unk28 - 0x12C), arg0->unk2C, 0xA01, 0x200);
}
