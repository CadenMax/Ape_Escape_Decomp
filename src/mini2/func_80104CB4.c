#include "ctx.h"

extern u8 D_8012C518[];
extern void func_80102540(int a, int b, u8 *c);

void func_80104CB4(int a, int b) {
    func_80102540(a, b, D_8012C518);
}
