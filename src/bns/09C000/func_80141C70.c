#include "ctx.h"

typedef struct {
    short unk00[0x19];
    short unk32;
    short unk34;
    short unk36;
} Entry;

typedef struct {
    int unk0;
    short unk4;
    short unk6;
    short unk8;
    short unkA;
} Arg;

typedef struct {
    unsigned char pad[0x8214];
    Entry *ptr;
} Big;

extern Big D_800EC410;
extern short D_801434D2;

int func_80141C70(Arg *arg) {
    Entry *e;
    int val;

    e = D_800EC410.ptr + arg->unk4;
    val = e->unk32;
    D_801434D2 = 0;
    if ((val >= arg->unk8) && (arg->unkA >= val)) {
        D_801434D2 = 1;
    }
    return 0;
}
