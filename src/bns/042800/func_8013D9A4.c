#include "ctx.h"

typedef struct SubEntry {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x14];
} SubEntry;

typedef struct Big {
    u8 pad0[0x8100];
    s32 unk8100;
    u8 pad8104[0x124];
    SubEntry *unk8228;
} Big;

typedef struct Ent {
    s16 unk0;
    s16 unk2;
    u8 pad4[4];
    s16 unk8;
    s16 unkA;
} Ent;

extern Big D_800EC410;
extern void EventCam_Start_8004D3BC(s32, Ent *);

s32 func_8013D9A4(Ent *arg0) {
    s16 temp_a0;
    s32 temp_v1;
    s32 idx;
    SubEntry *p;

    temp_a0 = arg0->unk8;
    if (temp_a0 < 0) {
        return 0;
    }
    if (arg0->unk2 != 0) {
        return 0;
    }
    p = D_800EC410.unk8228;
    idx = temp_a0 * 24;
    p = (SubEntry *)((u8 *)p + idx);
    temp_v1 = p->unk2;
    if (temp_v1 == 1) {
        arg0->unk2 = temp_v1;
        EventCam_Start_8004D3BC(arg0->unkA - 1, arg0);
        D_800EC410.unk8100 = 3;
    }
    return 0;
}
