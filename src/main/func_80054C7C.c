#include "ctx.h"

typedef struct Struct800EC410 {
    u8 unk0[0x812C];
    u16 unk812C;
} Struct800EC410;

extern Struct800EC410 D_800EC410;

extern void func_8013FC98(void);
extern void func_8013EA38(void);
extern void func_8013DAEC(void);

void func_80054C7C(void) {
    switch (D_800EC410.unk812C) {
    case 3:
    case 33:
        func_8013FC98();
        break;
    case 15:
        func_8013EA38();
        break;
    case 7:
    case 14:
        func_8013DAEC();
        break;
    }
}
