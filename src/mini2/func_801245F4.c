#include "ctx.h"

typedef struct Chan {
    u8 pad0[0xC];
    s32 unkC;
    u8 *unk10;
    u8 pad14[9];
    u8 unk1D;
    u8 pad1E;
    u8 unk1F;
    u8 unk20;
    u8 pad21[3];
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27;
    u8 pad28[9];
    u8 unk31;
    u8 pad32;
    u8 unk33;
    u8 pad34[0xAE];
    u8 unkE2;
    u8 unkE3;
    u8 padE4;
    u8 unkE5;
    u8 unkE6;
    u8 padE7;
    u16 unkE8;
    u16 unkEA;
    u16 unkEC;
    u8 padEE[0x26];
    s32 unk114;
    u8 pad118[8];
} Chan;

typedef struct SndCtrl {
    u8 pad0[0x1E];
    u8 unk1E;
    u8 unk1F;
    u16 unk20;
    u16 unk22;
    u16 unk24;
} SndCtrl;

extern Chan D_8016F3F8[];
extern SndCtrl D_80170F00;
extern u8 *func_801244E0(u8, u8, u8);

s16 func_801245F4(s32 arg0, s32 arg1, s32 arg2) {
    Chan *base = D_8016F3F8;
    SndCtrl *ctrl = &D_80170F00;
    Chan *p;
    u8 *data;
    s16 ret = -1;
    s16 i;

    data = func_801244E0(arg0, arg1, arg2);
    if (data != 0) {
    p = base;
    for (i = 0; i < 0x18; i++, p++) {
        if ((*(s32 *)&p->unk24 & 0xFF00FF) == 0) {
            p->unk26 = 1;
            p->unk27 = 1;
            p->unk25 = 0;
            p->unk114 = 0;
            p->unkE3 = 0;
            p->unk10 = data;
            p->unkC = 0;
            p->unk20 = arg0;
            p->unk1D = arg1;
            p->unk1F = arg2;
            if (ctrl->unk1F != 0) {
                p->unkE6 = 1;
                ctrl->unk1F = 0;
            }
            p->unkE2 = 0;
            p->unk31 = 0;
            p->unk33 = 0;
            p->unkEC = 0;
            p->unkEA = 0;
            p->unkE5 = 0;
            if (ctrl->unk1E != 0) {
                p->unkE5 = 1;
                p->unkEA = ctrl->unk22;
                p->unkEC = ctrl->unk24;
                p->unkE8 = ctrl->unk20;
                ctrl->unk20 = 0;
                ctrl->unk24 = 0;
                ctrl->unk22 = 0;
                ctrl->unk1E = 0;
            }
            ret = i;
            break;
        }
    }
    }
    return ret;
}
