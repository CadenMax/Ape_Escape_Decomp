#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct_D_800EC410;

extern UnkStruct_D_800EC410 D_800EC410;

extern void func_8013FCE0(void);
extern void func_80141CFC(void);
extern void func_80055348(void);

void func_800547A0(void) {
    switch (D_800EC410.unk812C) {
    case 12:
        func_8013FCE0();
        break;
    case 22:
        func_80141CFC();
        break;
    default:
        func_80055348();
        break;
    }
}
