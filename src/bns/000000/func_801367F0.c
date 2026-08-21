#include "ctx.h"

typedef struct {
    s16 unk0;
    s8 pad[0x4076];
} Struct801367F0_Entry;

typedef struct {
    s8 pad0[0xC];
    s32 unkC;
    s8 pad10[0x5E];
    Struct801367F0_Entry entries[2];
} Struct801367F0_Global;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct801367F0_Params;

extern Struct801367F0_Global D_800EC410;
extern void func_80028A58(Struct801367F0_Params *arg0, s32 arg1, s32 arg2);

void func_801367F0(void) {
    Struct801367F0_Params sp10;
    Struct801367F0_Params sp18;

    sp18.unk0 = 0;
    sp18.unk2 = D_800EC410.entries[D_800EC410.unkC].unk0;
    sp18.unk4 = 0x180;
    sp18.unk6 = 0x100;
    sp10 = sp18;
    func_80028A58(&sp10, 0, D_800EC410.entries[D_800EC410.unkC ^ 1].unk0);
}
