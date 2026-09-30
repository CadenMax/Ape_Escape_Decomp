#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u8 pad0[6];
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[0x2C];
} Entry;

typedef struct Big {
    u8 pad0[0x8214];
    Entry *unk8214;
} Big;

extern Big D_800EC410;

extern void func_80058658(Zako *, s32);
extern void func_8005868C(Zako *, s32);
extern void func_8013D3B8(Zako *);
extern s16 func_8013D000(Zako *);
extern s32 func_8013D0B0(Zako *, s32, s32);
extern void func_800585F0(Zako *, s16, s16, s16);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void func_8013D294(Zako *);
extern void func_8013D430(Zako *);

void func_8013D518(Zako *arg0) {
    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->unk4A = -0x4000;
        arg0->pathIdx = 0;
        arg0->unk44 = 0;
        arg0->unk48 = 0;
        arg0->flags.w &= ~0x1000;
        arg0->flags.w &= ~1;
        if (arg0->pathLen != 0) {
            func_80058658(arg0, 0);
            func_8005868C(arg0, 1);
        }
        arg0->flags.w |= 0x40;
        D_800EC410.unk8214[arg0->unk70].unk6 = 0xFA;
        D_800EC410.unk8214[arg0->unk70].unkA = 0xFA;
        arg0->anim = 0;
        arg0->animFrame = *arg0->animTable;
        arg0->flags.w |= 8;
    }
    func_8013D3B8(arg0);
    func_8013D000(arg0);
    func_800585F0(arg0, func_8013D0B0(arg0, 0x14, 8), 0, 0);
    Obj_ApplyVelocity_80055510(arg0);
    func_8013D294(arg0);
    func_8013D430(arg0);
}
