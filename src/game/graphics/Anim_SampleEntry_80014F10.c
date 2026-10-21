#include "ctx.h"

typedef struct {
    u16 start;                          // first animFrame of the animation
    u16 end;                            // last animFrame
    u16 framesPerKey;                   // animFrames per animData key: key = (animFrame - start) / framesPerKey, blend = remainder * 0x1000 / framesPerKey
    u16 firstKey;                       // animData key of the animation's first frame
} UnkAnimEntry;

typedef struct {
    u8 unk0[0x5C];
    u16 animFrame;                      // current animation frame
    u16 animId;                         // animation id, index into animTable
    u8 unk60[0x10C];
    UnkAnimEntry *unk16C;               // unused here (the entry comes in as e); Anim_SampleTable_80014E54 reads animTable at this offset, and this function's only caller (Capture_Draw) passes D_800F5170_captureModel
} UnkAnimObj;

extern void Anim_BlendFrames_80014FC0(UnkAnimObj *, s32, s32, s32);
void Anim_SampleEntry_80014F10(UnkAnimObj *anim, UnkAnimEntry *e) {
    UnkAnimEntry *entry = e;
    s32 time;
    s32 total;
    s32 frac;

    time = anim->animFrame - entry->start;
    total = (time << 12) / entry->framesPerKey;
    frac = total;

    if (total < 0) {
        frac = total + 0xFFF;
    }

    time = (time / entry->framesPerKey) + entry->firstKey;
    Anim_BlendFrames_80014FC0(anim, time, time + 1, total - ((frac >> 12) << 12));
}
