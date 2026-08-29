#include "ctx.h"

typedef struct Obj56 {
    u8 unk0[0xE];
    s16 unkE;
    u8 unk10[0x8];
    u16 unk18;
    u8 unk1A[0x1E];
} Obj56;

typedef struct Obj32 {
    u8 unk0[0x16];
    s16 unk16;
    u8 unk18[0x8];
} Obj32;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Arg;

typedef struct Big {
    u8 unk0[0x8214];
    Obj56 *unk8214;
} Big;

extern Big D_800EC410;
extern Obj32 *D_800B4E24;

s32 func_80140E68(Arg *arg0) {
    Obj56 *temp;
    s16 idx;

    temp = D_800EC410.unk8214 + arg0->unk4;
    temp->unk18 = (temp->unk18 & 0xFFF0) | 1;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    idx = temp->unkE;
    if (idx >= 0) {
        D_800B4E24[idx].unk16 = 0;
    }
    return 0;
}
