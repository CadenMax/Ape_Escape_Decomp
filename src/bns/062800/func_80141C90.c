#include "ctx.h"

typedef struct Actor {
    char pad00[0x44];
    s16 unk44;
    char pad46[0x5C - 0x46];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    char pad80[0x88 - 0x80];
    u16 *unk88;
    u16 unk8C;
    char pad8E[0xA0 - 0x8E];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xE0 - 0xB2];
    u32 unkE0;
} Actor;

extern void func_80058658(Actor *, s32);
extern void func_8005868C(Actor *, s32);
extern s32 func_8013D0C8(void);
extern void func_80051EB8(Actor *, s32);
extern void func_80058154(Actor *, s16);
extern void func_8005698C(Actor *);

void func_80141C90(Actor *arg0) {
    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unkA0 = 0x64;
        arg0->unkB0 = 0x5B;
        arg0->unkE0 = (arg0->unkE0 & ~0x1000) | 0x200;
        if (arg0->unk8C != 0) {
            func_80058658(arg0, 0);
            func_8005868C(arg0, 1);
        }
        arg0->unk7F = 0;
        arg0->unk5C = *arg0->unk88;
        arg0->unkE0 |= 8;
    }
    if (func_8013D0C8() != 0) {
        func_80051EB8(arg0, 0);
        return;
    }
    func_80058154(arg0, arg0->unk44);
    if (arg0->unk8C == 0) {
        func_8005698C(arg0);
    }
}
