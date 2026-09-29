#include "ctx.h"

typedef struct Struct800EC2A0 {
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0xC];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Struct800EC2A0;

typedef struct ScratchPad {
    s16 unk0;
    s16 unk2;
    u16 unk4;
} ScratchPad;

extern Struct800EC2A0 D_800EC2A0_player;

s32 func_80065420(void) {
    ScratchPad *sp;
    u32 val;

    sp = (ScratchPad *)0x1F800000;
    val = D_800EC2A0_player.unk50;
    return ((val >> 28) == 0xA) && ((val & 0xF000) != 0x3000) &&
           ((val & 0xF000) != 0x9000) &&
           (((sp->unk0 * D_800EC2A0_player.unk60) +
             ((s16)sp->unk4 * D_800EC2A0_player.unk64)) < (s32)0xFF225000);
}
