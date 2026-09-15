#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Range;

typedef struct {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 pad80[0x8];
    Range *unk88;
} Actor;

void func_8013D9EC(Actor *arg0, s32 arg1) {
    s32 len = arg0->unk88[arg0->unk7F].unk2 - arg0->unk88[arg0->unk7F].unk0;
    s32 cur = arg0->unk5C;
    s32 elapsed = cur - arg0->unk88[arg0->unk7F].unk0;

    if (len / 2 < elapsed) {
        arg0->unk5C = cur + 2;
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk7F = arg1;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
    } else if (arg0->unk88[arg0->unk7F].unk0 >= cur - 3) {
        arg0->unk7F = arg1;
        arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
    } else {
        arg0->unk5C = cur - 3;
    }
}
