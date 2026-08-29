#include "ctx.h"

extern void func_80069918(int, void *);

void func_80140338(u16 *arg0) {
    u16 sp[3];
    s32 i;

    sp[0] = arg0[0];
    sp[1] = arg0[1];
    sp[2] = arg0[2];
    i = 0;
    do {
        func_80069918(0xA, sp);
        if (i & 1) {
            func_80069918(0x16, sp);
        }
        i += 1;
    } while (i < 0x10);
    func_80069918(5, sp);
    func_80069918(0x108, sp);
}
