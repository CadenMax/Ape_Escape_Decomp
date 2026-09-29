#include "ctx.h"

typedef struct {
    char unk0[2];
    s16 unk2;
    char unk4[0x14];
} Slot;

typedef struct {
    char unk0[2];
    s16 unk2;
    char unk4[4];
    s16 unk8;
    char unkA[2];
    s16 unkC;
} Arg;

typedef struct {
    char pad0[0x8100];
    s32 unk8100;
    char pad1[0x124];
    Slot *unk8228;
} Main;

extern Main D_800EC410;
extern s16 D_800EC2F8;
extern void EventCam_Start_8004D3BC(s32);

s32 func_800931F0(Arg *arg0) {
    s16 idx;
    s32 state;
    Slot *p;

    idx = arg0->unk8;
    if (idx < 0) {
        return 0;
    }
    if (arg0->unk2 != 0) {
        return 0;
    }
    p = &D_800EC410.unk8228[idx];
    state = p->unk2;
    if (state == 1) {
        EventCam_Start_8004D3BC(arg0->unkC - 1);
        D_800EC410.unk8100 = 7;
        D_800EC2F8 = -1;
        arg0->unk2 = state;
    }
    return 0;
}
