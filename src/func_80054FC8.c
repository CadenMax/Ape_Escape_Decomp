#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;
extern void func_8013F740(void);
extern void func_8013E200(void);

void func_80054FC8(void) {
    if (D_800EC410.unk812C != 0xA) {
        if (D_800EC410.unk812C == 0x11) {
            func_8013F740();
        }
    } else {
        func_8013E200();
    }
}
