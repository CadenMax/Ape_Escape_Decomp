#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

extern void func_8013D67C(void);
extern void func_8013E8B4(void);

void func_800549B8(void) {
    switch (D_800EC410.unk812C) {
    case 33:
    case 8:
        func_8013D67C();
        break;
    case 9:
        func_8013E8B4();
        break;
    }
}
