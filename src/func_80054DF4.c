#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

extern void func_801407F8(void);
extern void func_8013DA5C(void);

void func_80054DF4(void) {
    switch (D_800EC410.unk812C) {
    case 4:
        func_801407F8();
        break;
    case 0x14:
        func_8013DA5C();
        break;
    }
}
