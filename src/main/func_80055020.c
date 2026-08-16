#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} GameState;

extern GameState D_800EC410;

extern void func_801411B8(void);
extern void func_8013EAF8(void);
extern void func_8013FF2C(void);

void func_80055020(void) {
    switch (D_800EC410.unk812C) {
    case 4:
    case 33:
        func_801411B8();
        break;
    case 9:
        func_8013EAF8();
        break;
    case 17:
        func_8013FF2C();
        break;
    }
}
