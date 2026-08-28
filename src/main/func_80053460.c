#include "ctx.h"

typedef struct Struct80053460 {
    char unk00[0x44];
    s16 unk44;
    s16 unk46;
    char unk48[0x7E - 0x48];
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    char unk81[0x8F - 0x81];
    u8 unk8F;
    char unk90[0xB0 - 0x90];
    s16 unkB0;
    char unkB2[0xE0 - 0xB2];
    u32 unkE0;
} Struct80053460;

extern void func_80052EF4(Struct80053460 *arg0);
extern void func_8005327C(Struct80053460 *, s32);
extern s32 func_800567D8(Struct80053460 *, s32, s32, s32);

void func_80053460(Struct80053460 *arg0) {
    u32 temp_v1;

    temp_v1 = arg0->unkE0;
    if ((temp_v1 >> 0x14) & 1) {
        arg0->unkE0 = temp_v1 & 0xFFEFFFFF;
        arg0->unk44 = 0x5A;
        arg0->unk46 = 0xE4;
        if ((func_800567D8(arg0, 0x5A, 0xB50, 0x600) != 0) && (arg0->unk7E == 0x49)) {
            arg0->unk80 = 0xA;
            arg0->unk8F = 0;
            func_8005327C(arg0, -0x2A);
            return;
        }
        func_80052EF4(arg0);
        arg0->unkB0 = 0x5B;
    }
}
