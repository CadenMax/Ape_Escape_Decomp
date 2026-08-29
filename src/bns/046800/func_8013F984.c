#include "ctx.h"

typedef struct Unk8013F984 {
    u8 unk00[0x5C];
    s16 unk5C;
    s16 unk5E;
    u8 unk60[0x1F];
    s8 unk7F;
    s8 unk80;
    u8 unk81[7];
    u16 *unk88;
} Unk8013F984;

extern void func_80052058(Unk8013F984 *, s32);
extern void func_80051E54(Unk8013F984 *);

void func_8013F984(Unk8013F984 *arg0) {
    arg0->unk80 = 3;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    func_80052058(arg0, 0x9F);
    arg0->unk5E = 1;
    func_80051E54(arg0);
}
