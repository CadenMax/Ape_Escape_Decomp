#include "ctx.h"

typedef struct Unk80141A98 {
    char unk00[0xA8];
    s16 unkA8;
    char unkAA[0xC2 - 0xAA];
    s16 unkC2;
    char unkC4[0xD4 - 0xC4];
    s16 unkD4;
} Unk80141A98;

extern int func_80141A20(int arg0);
extern void func_80141A40(s16 *arg0, int arg1);

void func_80141A98(Unk80141A98 *arg0) {
    arg0->unkD4 += func_80141A20(arg0->unkA8 - arg0->unkC2) * 20;
    func_80141A40(&arg0->unkD4, 0x17C);
    arg0->unkC2 = arg0->unkA8;
}
