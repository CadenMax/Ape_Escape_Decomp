#include "ctx.h"

typedef struct Elem {
    char pad[0x38];
} Elem;

typedef struct Arg {
    char pad0[4];
    s16 unk4;
    char pad6[2];
    s16 unk8;
} Arg;

typedef struct Ctx {
    char pad0[0x8214];
    Elem *unk8214;
} Ctx;

extern Ctx D_800EC410;

extern s32 func_80087C0C(s32, s32, s32, Elem *);

s32 func_80144870(Arg *arg0) {
    func_80087C0C(0xB1, arg0->unk8, 0x1000, &D_800EC410.unk8214[arg0->unk4]);
    return 0;
}
