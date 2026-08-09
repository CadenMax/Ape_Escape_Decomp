#include "ctx.h"

typedef struct {
    char pad[0x812C];
    u16 unk812C;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;

extern void func_8013EA18(void);
extern void func_8013D51C(void);
extern void func_8013ECD4(void);

void func_80054EB4(void) {
    switch (D_800EC410.unk812C) {
    case 11:
        func_8013EA18();
        break;
    case 12:
        func_8013D51C();
        break;
    case 13:
        func_8013ECD4();
        break;
    }
}
