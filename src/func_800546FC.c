#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

extern void func_8013DF54(void);
extern void func_80140880(void);
extern void func_8014116C(void);
extern void func_8013F504(void);

void func_800546FC(void) {
    switch (D_800EC410.unk812C) {
    case 2:
        func_8013DF54();
        break;
    case 3:
        func_80140880();
        break;
    case 10:
        func_8014116C();
        break;
    case 9:
        func_8013F504();
        break;
    }
}
