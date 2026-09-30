#include "ctx.h"
#include "zako.h"

typedef struct UnkD80144690 {
    u8 unk00[0x70];
} UnkD80144690;

extern UnkD80144690 D_80144690[4];

extern void func_8013F4B0(Zako *, UnkD80144690 *, s32);
extern void func_8013FD48(void);

void func_8013FD8C(Zako *arg0) {
    func_8013F4B0(arg0, &D_80144690[0], 0x85);
    func_8013F4B0(arg0, &D_80144690[1], 0x86);
    func_8013F4B0(arg0, &D_80144690[2], 0xB4);
    func_8013F4B0(arg0, &D_80144690[3], 0x87);
    arg0->unk8F = 0;
    func_8013FD48();
}
