#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

extern void func_8013E778(void);
extern void func_8013FAEC(void);

void func_8005469C(void) {
    switch (D_800EC410.unk812C) {
    case 0xC:
        func_8013E778();
        break;
    case 0xD:
        func_8013FAEC();
        break;
    }
}
