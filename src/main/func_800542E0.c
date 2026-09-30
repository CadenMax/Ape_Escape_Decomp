#include "ctx.h"
#include "zako.h"

extern void func_80055F3C(Zako *, s32);
extern void func_80058154(Zako *, s16);
extern void func_80055E8C(Zako *, s32);
extern void func_80055BBC(Zako *, s32);
extern void func_80056400(Zako *, s32);
extern void func_80054240(Zako *);

void func_800542E0(Zako *arg0) {
    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->unkA0 = 0x32;
        arg0->turnSpeed = 0x5B;
        arg0->unk44 = 0x5A;
        arg0->unk48 = 0x201;
        arg0->unk4A = -0x7EFD;
        arg0->viewRadius = 0x1C;
        arg0->unkCD = 3;
        arg0->anim = 0;
        arg0->homeY -= 0xC8;
        arg0->posY = arg0->homeY;
        arg0->animFrame = *arg0->animTable;
        func_80055F3C(arg0, 8);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (arg0->state == 1) {
        func_80055E8C(arg0, 8);
        func_80055BBC(arg0, 8);
        func_80056400(arg0, 0x14);
    }
    func_80054240(arg0);
}
