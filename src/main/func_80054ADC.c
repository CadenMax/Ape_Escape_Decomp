#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

extern void func_8013D484(void);
extern void func_8013FE8C(void);

void func_80054ADC(void) {
    switch (D_800EC410.unk812C) {
    case 5:
        func_8013D484();
        break;
    case 20:
    case 33:
        func_8013FE8C();
        break;
    }
}
