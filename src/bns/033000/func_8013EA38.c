#include "ctx.h"

typedef struct Obj8013EA38 {
    char pad0[0x50];
    u32 unk50;
    char pad54[0x80 - 0x54];
    u8 unk80;
} Obj8013EA38;

extern s32 D_80141158;
extern void func_8013E994(void);

void func_8013EA38(Obj8013EA38 *arg0) {
    if ((arg0->unk50 >> 0x1C) == 5) {
        D_80141158 = 1;
        func_8013E994();
        return;
    }
    if (arg0->unk80 == 1) {
        arg0->unk80 = 2;
    }
}
