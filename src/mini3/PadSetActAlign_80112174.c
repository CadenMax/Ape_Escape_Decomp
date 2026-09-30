#include "ctx.h"

extern void *(*D_80118C14)(int);
extern void func_80113458(void *, int);

void PadSetActAlign_80112174(int port, int data) {
    func_80113458(D_80118C14(port), data);
}
