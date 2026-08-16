#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

extern void func_801407DC(void);
extern void func_8013EEB4(void);

void func_800550EC(void) {
    if (D_800EC410.unk812C != 0x15) {
        if (D_800EC410.unk812C == 0x16) {
            func_801407DC();
        }
    } else {
        func_8013EEB4();
    }
}
