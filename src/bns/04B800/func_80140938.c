#include "ctx.h"

typedef struct Unk56 {
    u8 unk0[0x38];
} Unk56;

typedef struct BigThing {
    u8 unk0[0x8214];
    Unk56 *unk8214;
} BigThing;

typedef struct ArgThing {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} ArgThing;

extern BigThing D_800EC410;

extern void func_80094C4C(s32 arg0, Unk56 *arg1, s16 *arg2);

s32 func_80140938(ArgThing *arg0) {
    func_80094C4C(arg0->unk8, &D_800EC410.unk8214[arg0->unk4], &arg0->unkE);
    return 0;
}
