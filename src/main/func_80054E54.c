#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

extern void func_8013E38C(void);
extern void func_8013EF7C(void);

void func_80054E54(void) {
    switch (D_800EC410.unk812C) {
    case 11:
        func_8013E38C();
        break;
    case 12:
        func_8013EF7C();
        break;
    }
}
