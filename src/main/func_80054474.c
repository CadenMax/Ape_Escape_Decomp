#include "ctx.h"

typedef struct Struct800EC410 {
    u8 unk0[0x812C];
    u16 unk812C;
    u16 unk812E;
} Struct800EC410;

extern Struct800EC410 D_800EC410;

extern void func_8013F408(void);
extern void func_80140984(void);
extern void func_80141760(void);
extern void func_801405CC(void);
extern void func_8013E150(void);
extern void func_8013E074(void);
extern void func_8013E02C(void);
extern void func_80055348(void);

void func_80054474(void) {
    switch (D_800EC410.unk812C) {
    case 5:
        func_8013F408();
        break;
    case 9:
        func_80140984();
        break;
    case 10:
        func_80141760();
        break;
    case 20:
        func_801405CC();
        break;
    case 21:
        if (D_800EC410.unk812E < 0x3B) {
            func_8013E150();
        } else {
            func_8013E074();
        }
        break;
    case 29:
        func_8013E02C();
        break;
    default:
        func_80055348();
        break;
    }
}
