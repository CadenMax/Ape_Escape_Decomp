#include "ctx.h"

typedef struct Elem24 {
    u8 pad0[0x16];
    s16 unk16;
} Elem24;

typedef struct Glob {
    u8 pad0[0x8100];
    s32 unk8100;
    u8 pad8104[0x24];
    u16 unk8128;
    u8 pad812A[0x2E];
    u16 unk8158;
    u8 pad815A[0xCE];
    Elem24 *unk8228;
} Glob;

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Actor;

extern Glob D_800EC410;
extern void func_8008FD10(s32, Actor *);
extern void EventCam_Start_8004D3BC(s32);

s32 func_80140590(Actor *arg0)
{
    Elem24 *elem;
    s16 temp;

    switch (arg0->unk2) {
    case 0:
        elem = &D_800EC410.unk8228[arg0->unk8];
        if (elem->unk16 > arg0->unkA) {
            if (D_800EC410.unk8158 == 8) {
                arg0->unk2 = 1;
            }
        }
        break;
    case 1:
        if (D_800EC410.unk8158 == 0) {
            func_8008FD10(arg0->unkE, arg0);
            func_8008FD10(arg0->unk10, arg0);
            arg0->unk2 = 2;
            if (D_800EC410.unk8128 != 0x13) {
                temp = arg0->unkC;
                if (temp > 0) {
                    EventCam_Start_8004D3BC(temp - 1);
                }
                D_800EC410.unk8100 = 7;
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
