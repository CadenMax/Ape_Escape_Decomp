#include "ctx.h"

typedef struct Unk80140504 {
    char unk00[0x24];
    char unk24[0x58];
    unsigned char unk7C;
} Unk80140504;

extern int func_8008850C(int arg0, int arg1, void *arg2);

void func_80140504(Unk80140504 *arg0) {
    arg0->unk7C = func_8008850C(0x70B4, 0x1000, &arg0->unk24);
}
