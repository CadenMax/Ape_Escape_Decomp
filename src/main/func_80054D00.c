#include "ctx.h"

typedef struct Struct800EC410 {
    u8 unk0[0x812C];
    u16 unk812C;
} Struct800EC410;

extern Struct800EC410 D_800EC410;

extern void func_80140F9C(void);
extern void func_8013DE74(void);
extern void func_8013ED60(void);
extern void func_8013EB9C(void);
extern void func_8013E774(void);
extern void func_8013FA2C(void);

void func_80054D00(void) {
    switch (D_800EC410.unk812C) {
    case 4:
        func_80140F9C();
        break;
    case 8:
        func_8013DE74();
        break;
    case 12:
        func_8013ED60();
        break;
    case 16:
        func_8013EB9C();
        break;
    case 29:
        func_8013E774();
        break;
    case 21:
        func_8013FA2C();
        break;
    }
}
