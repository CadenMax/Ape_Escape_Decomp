#include "ctx.h"
#include "zako.h"

extern u8 D_80141788[];

extern void func_8013D37C(Zako *, u8 *, int);
extern void func_8013DC14(void);

void func_8013E464(Zako *arg0) {
    func_8013D37C(arg0, D_80141788, 0x85);
    func_8013D37C(arg0, D_80141788 + 0x70, 0x86);
    func_8013D37C(arg0, D_80141788 + 0xE0, 0xB4);
    func_8013D37C(arg0, D_80141788 + 0x150, 0x87);
    arg0->unk8F = 0;
    func_8013DC14();
}
