#include "ctx.h"
#include "zako.h"

typedef struct Frame {
    s16 unk0;
    u16 unk2;
} Frame;

extern void func_8013F5D4(void);
extern void func_80058154(Zako *, s16);
extern void func_8013F484(Zako *, s16, s16, s16);
extern void func_8013F644(Zako *);
extern void func_8013F738(Zako *);
extern s32 func_8013F4F0(Zako *, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);

void func_8013F7E0(Zako *arg0) {
    u16 temp_v1_2;

    if (!((arg0->flags.w >> 3) & 1)) {
        func_8013F5D4();
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (!((arg0->flags.w >> 2) & 1)) {
        func_8013F484(arg0, arg0->rootTrans[0], arg0->rootTrans[1], arg0->rootTrans[2]);
    }
    if (arg0->kbMode != 0) {
        if (arg0->velY > 0) {
            func_8013F644(arg0);
        }
        return;
    }
    switch (arg0->state) {
    case 1:
        func_8013F738(arg0);
        return;
    case 2:
        temp_v1_2 = ((Frame *)arg0->animTable)[arg0->anim].unk2;
        if (arg0->animFrame == temp_v1_2) {
            arg0->unk8F++;
            arg0->animFrame = temp_v1_2 - 1;
            if (func_8013F4F0(arg0, 8, arg0->unk8F) != 0) {
                Zako_Kill_80051EB8(arg0, 1);
                Zako_DropItems_8005218C(arg0);
            }
        }
        return;
    }
}
