#include "ctx.h"

typedef struct Struct80141C74 {
    char pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    char pad2E[0xB4 - 0x2E];
    s32 unkB4;
    char padB8[0xE0 - 0xB8];
    s32 unkE0;
} Struct80141C74;

extern s32 func_8005830C(void *arg0, s32 arg1);
extern s32 func_80058240(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void func_80141C74(Struct80141C74 *arg0) {
    if (!(arg0->unkE0 & 1)) {
        if (func_8005830C(arg0, 0) == 6) {
            arg0->unkE0 |= 1;
            return;
        }
        arg0->unkB4 = func_80058240(arg0, 0xC8, arg0->unk24, arg0->unk28, arg0->unk2C, 0x401, 0x202);
    }
}
