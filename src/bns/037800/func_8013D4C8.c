#include "ctx.h"

typedef struct Sub {
    char pad0[4];
    u16 unk4;
} Sub;

typedef struct Ent {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    Sub *unk88;
    char pad8C[0xAE - 0x8C];
    s16 unkAE;
} Ent;

extern int func_8005830C(Ent *, int);
extern void func_80051E54(Ent *);

int func_8013D4C8(Ent *arg0) {
    if (func_8005830C(arg0, 0) == 6) {
        arg0->unk80 = 2;
        arg0->unk7F = 1;
        arg0->unk5C = arg0->unk88->unk4;
        func_80051E54(arg0);
        arg0->unkAE = 0;
    }
}
