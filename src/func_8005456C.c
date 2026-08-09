#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} Struct800EC410;

extern Struct800EC410 D_800EC410;

extern void func_8013F2E0(void);
extern void func_8013F460(void);
extern void func_80140348(void);
extern void func_80055348(void);

void func_8005456C(void) {
    switch (D_800EC410.unk812C) {
    case 11:
        func_8013F2E0();
        break;
    case 12:
        func_8013F460();
        break;
    case 13:
        func_80140348();
        break;
    default:
        func_80055348();
        break;
    }
}
