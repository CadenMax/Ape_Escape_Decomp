#include "ctx.h"

typedef struct Struct800EC410 {
    char unk0[0x812C];
    u16 unk812C;
} Struct800EC410;

extern Struct800EC410 D_800EC410;

extern void func_8013D2BC(void);
extern void func_8013D630(void);
extern void func_801424D4(void);
extern void func_8013D7AC(void);
extern void func_80055348(void);

void func_800543D0(void) {
    switch (D_800EC410.unk812C) {
    case 6:
    case 33:
        func_8013D2BC();
        break;
    case 27:
        func_8013D630();
        break;
    case 17:
        func_801424D4();
        break;
    case 16:
        func_8013D7AC();
        break;
    default:
        func_80055348();
        break;
    }
}