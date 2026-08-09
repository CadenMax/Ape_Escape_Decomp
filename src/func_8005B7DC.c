#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} EntryA;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad[0x12];
} EntryB;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} OutVec;

typedef struct {
    u8 pad0[0x8224];
    EntryA *unk8224;
    EntryB *unk8228;
    u8 pad1[0x290 - 0x22C];
    s32 unk8290;
} Globals;

extern Globals D_800EC410;

s32 func_8005B7DC(s16 arg0, OutVec *arg1) {
    s32 i;
    s32 total;

    total = 0;
    for (i = 0; i < D_800EC410.unk8290; i++) {
        total += D_800EC410.unk8224[i].unk0;
    }
    if (arg0 >= total) {
        return -1;
    }
    arg1->unk0 = D_800EC410.unk8228[arg0].unk0;
    arg1->unk2 = D_800EC410.unk8228[arg0].unk2;
    arg1->unk4 = D_800EC410.unk8228[arg0].unk4;
    return 0;
}
