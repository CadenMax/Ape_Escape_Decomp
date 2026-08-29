#include "ctx.h"

typedef struct Unk8013E730 {
    u8 unk00[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 unk2E[0x73 - 0x2E];
    u8 unk73;
    u8 unk74[0x10];
} Unk8013E730;

extern u32 D_800EC410;
extern void func_8013D9A8(Unk8013E730 *);

void func_8013DAC8(Unk8013E730 *arg0, u8 arg1, void *arg2) {
    if (((D_800EC410 % 5) == 0) || ((D_800EC410 % 17) == 0)) {
        func_8013D9A8(arg0);
    }
}
