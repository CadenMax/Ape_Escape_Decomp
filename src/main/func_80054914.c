#include "ctx.h"

typedef struct Unk800EC410 {
    u8 unk0[0x812C];
    u16 unk812C;
} Unk800EC410;

extern Unk800EC410 D_800EC410;

extern void func_80140264(void);
extern void func_8013EED0(void);
extern void func_8013FF9C(void);
extern void func_8013D1BC(void);

void func_80054914(void) {
    switch (D_800EC410.unk812C) {
    case 10:
        func_80140264();
        break;
    case 3:
        func_8013EED0();
        break;
    case 9:
        func_8013FF9C();
        break;
    case 15:
        func_8013D1BC();
        break;
    }
}
