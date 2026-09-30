#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} UnkAnimEntry;

typedef struct {
    u8 unk0[0x5C];
    u16 unk5C;
    u16 unk5E;
    u8 unk60[0x10C];
    UnkAnimEntry *unk16C;
} UnkAnimObj;

extern void Anim_BlendFrames_80014FC0(UnkAnimObj *, s32, s32, s32);

void Anim_SampleTable_80014E54(UnkAnimObj *arg0) {
    UnkAnimEntry *entry;
    s32 time;
    s32 total;
    s32 frac;

    entry = &arg0->unk16C[arg0->unk5E];
    time = arg0->unk5C - entry->unk0;
    total = (time << 12) / entry->unk4;
    frac = total;
    if (total < 0) {
        frac = total + 0xFFF;
    }
    time = (time / entry->unk4) + entry->unk6;
    Anim_BlendFrames_80014FC0(arg0, time, time + 1, total - ((frac >> 12) << 12));
}
