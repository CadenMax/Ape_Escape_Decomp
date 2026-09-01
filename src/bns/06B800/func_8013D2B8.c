#include "ctx.h"

typedef struct Unk8013D2B8 {
    char pad0[0x5C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[0x88 - 0x80];
    u16 *unk88;
} Unk8013D2B8;

extern s32 func_8002FB70(s16);

s16 func_8013D2B8(Unk8013D2B8 *arg0, s16 arg1, s16 arg2) {
    u16 *ptr;
    s32 range;
    s32 base;
    s32 phase;

    ptr = (u16 *)((s32)arg0->unk7F * 4 + (s32)arg0->unk88);
    range = ptr[1];
    base = ptr[0];
    range -= base;
    phase = ((((s32)arg0->unk5C - base + 0x1A) % range) << 12) / range + 0xC00;
    return (s16)((func_8002FB70((s16)(phase % 0x1000)) * (arg1 - arg2)) >> 13) + (arg1 + arg2) / 2;
}
