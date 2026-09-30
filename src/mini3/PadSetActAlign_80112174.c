#include "ctx.h"

extern void *(*D_80118C14)(int);
extern void func_80113458(void *, int);

void PadSetActAlign_80112174(int arg0, int arg1) {
    func_80113458(D_80118C14(arg0), arg1);
}
