#include "ctx.h"
#include "zako.h"

typedef struct SubEntry {
    s16 unk0;
    u16 unk2;
} SubEntry;

extern void func_8013EE80();
extern void func_80058154(Zako *, s16);
extern void func_8013ED30(Zako *, s16, s16, s16);
extern void func_8013EEF0(Zako *);
extern void func_8013EFE4(Zako *);
extern s32 func_8013ED9C(Zako *, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);

void func_8013F08C(Zako *arg0) {
    u16 temp;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        func_8013EE80();
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (((arg0->flags.w >> 2) & 1) == 0) {
        func_8013ED30(arg0, arg0->rootTrans[0], arg0->rootTrans[1], arg0->rootTrans[2]);
    }
    if (arg0->kbMode != 0) {
        if (arg0->velY > 0) {
            func_8013EEF0(arg0);
        }
        return;
    }
    switch (arg0->state) {
    case 1:
        func_8013EFE4(arg0);
        return;
    case 2:
        temp = ((SubEntry *)arg0->animTable)[arg0->anim].unk2;
        if (arg0->animFrame == temp) {
            arg0->unk8F = arg0->unk8F + 1;
            arg0->animFrame = temp - 1;
            if (func_8013ED9C(arg0, 8, arg0->unk8F) != 0) {
                Zako_Kill_80051EB8(arg0, 1);
                Zako_DropItems_8005218C(arg0);
            }
        }
        return;
    }
}
