#include "ctx.h"

typedef struct Struct800EC410 {
    u8 unk0[0x812C];
    u16 unk812C;
} Struct800EC410;

extern Struct800EC410 D_800EC410;

extern void func_8013DB38(void);
extern void func_801403E0(void);
extern void func_8013D714(void);
extern void func_80141FDC(void);
extern void func_8013EA6C(void);

void func_80054870(void) {
    switch (D_800EC410.unk812C) {
    case 8:
        func_8013DB38();
        break;
    case 9:
        func_801403E0();
        break;
    case 6:
    case 33:
        func_8013D714();
        break;
    case 17:
        func_80141FDC();
        break;
    case 27:
        func_8013EA6C();
        break;
    }
}