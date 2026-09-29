#include "ctx.h"

typedef struct Slot8013D08C {
    char pad0[0x16];
    s16 unk16;
} Slot8013D08C;

typedef struct Main8013D08C {
    char pad0[0x8100];
    s32 unk8100;
    char pad1[0x24];
    u16 unk8128;
    char pad2[0x2E];
    u16 unk8158;
    char pad3[0xCE];
    Slot8013D08C *unk8228;
} Main8013D08C;

typedef struct Arg8013D08C {
    char pad0[2];
    s16 unk2;
    char pad4[4];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Arg8013D08C;

extern Main8013D08C D_800EC410;
extern void func_8008FD10(s32, Arg8013D08C *);
extern void EventCam_Start_8004D3BC(s32);

s32 func_8013D08C(Arg8013D08C *arg0) {
    Slot8013D08C *p;

    switch (arg0->unk2) {
    case 0:
        p = (Slot8013D08C *)((char *)D_800EC410.unk8228 + arg0->unk8 * 0x18);
        if (p->unk16 > arg0->unkA && D_800EC410.unk8158 == 8) {
            arg0->unk2 = 1;
        }
        break;
    case 1:
        if (D_800EC410.unk8158 == 0) {
            func_8008FD10(arg0->unkE, arg0);
            func_8008FD10(arg0->unk10, arg0);
            arg0->unk2 = 2;
            if (D_800EC410.unk8128 != 0x13) {
                if (arg0->unkC > 0) {
                    EventCam_Start_8004D3BC(arg0->unkC - 1);
                    D_800EC410.unk8100 = 7;
                }
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
