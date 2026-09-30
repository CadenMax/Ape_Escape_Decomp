#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Range;

typedef struct {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x16];
    Range *unk74;
    u16 unk78;
    u8 unk7A;
    u8 unk7B;
} Actor;

void SpecterLand_BossStepAnim_8013EF44(Actor *arg0) {
    arg0->unk5C++;
    if (arg0->unk5C == arg0->unk74[arg0->unk78].unk2) {
        arg0->unk7A = 0;
    }
    if (arg0->unk74[arg0->unk78].unk2 < arg0->unk5C) {
        if (arg0->unk7B == 1) {
            arg0->unk5C = arg0->unk5C - 1;
        } else {
            arg0->unk5C = arg0->unk74[arg0->unk78].unk0;
        }
    }
}
