#include "ctx.h"

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s8  pad4[0x14];
} Entry;

typedef struct Big {
    s8 pad0[0x8100];
    s32 unk8100;
    s8 pad8104[0x8228 - 0x8104];
    Entry *unk8228;
} Big;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg;

extern Big D_800EC410;
extern void EventCam_Start_8004D3BC(s32);

s32 func_8013EF7C(Arg *arg0) {
    s32 temp;
    Entry *e;

    if (arg0->unk2 == 0) {
        e = (Entry *)((u8 *)D_800EC410.unk8228 + arg0->unk8 * sizeof(Entry));
        temp = e->unk2;
        if (temp == 1) {
            arg0->unk2 = temp;
            EventCam_Start_8004D3BC(3);
            arg0->unk6 = 0;
            D_800EC410.unk8100 = 7;
        }
    }
    return 0;
}
