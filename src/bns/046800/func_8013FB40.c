#include "ctx.h"

typedef struct Unk8013FB40 {
    u8 unk00[0xCF];
    u8 unkCF;
} Unk8013FB40;

extern void func_8013F984(Unk8013FB40 *arg0);

void func_8013FB40(Unk8013FB40 *arg0) {
    if (arg0->unkCF == 4) {
        func_8013F984(arg0);
        arg0->unkCF = 0;
    }
}
