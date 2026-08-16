#include "ctx.h"

typedef struct UnkStruct800EC410 {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

extern void func_8013EF54(void);
extern void func_8013F08C(void);
extern void func_8013F7E0(void);
extern void func_80055348(void);

void func_80054608(void) {
    switch (D_800EC410.unk812C) {
    case 21:
        func_8013F7E0();
        break;
    case 5:
        func_8013EF54();
        break;
    case 15:
        func_8013F08C();
        break;
    default:
        func_80055348();
        break;
    }
}
