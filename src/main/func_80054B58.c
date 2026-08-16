#include "ctx.h"

typedef struct {
    char unk0[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

extern void func_8013EFBC(void);
extern void func_8013E340(void);
extern void func_8013D770(void);

void func_80054B58(void) {
    switch (D_800EC410.unk812C) {
    case 13:
        func_8013EFBC();
        break;
    case 29:
        func_8013E340();
        break;
    case 7:
    case 14:
        func_8013D770();
        break;
    }
}
