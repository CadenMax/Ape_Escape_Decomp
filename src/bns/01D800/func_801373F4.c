#include "ctx.h"

extern short D_80139B70[2];
extern void func_8008DE90(short a, short b);
extern void func_8008DEA8(int a);

void func_801373F4(int arg0) {
    func_8008DE90(D_80139B70[0], D_80139B70[1]);
    func_8008DEA8(arg0);
}
