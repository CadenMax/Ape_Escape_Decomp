#include "ctx.h"

extern void func_8013FB20(void);
extern void func_8013D810(void);

typedef struct {
    char pad[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

void func_80054810(void) {
    switch (D_800EC410.unk812C) {
    case 0x11:
        func_8013FB20();
        break;
    case 0x1B:
        func_8013D810();
        break;
    }
}
