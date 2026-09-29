#include "ctx.h"

typedef struct S_80055510 {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x64];
    s16 unk94;
    s16 unk96;
    s16 unk98;
} S_80055510;

// Adds the object's velocity (+0x94/96/98) to its position (+0x24/28/2C).
void Obj_ApplyVelocity_80055510(S_80055510 *arg0) {
    arg0->unk24 += arg0->unk94;
    arg0->unk28 += arg0->unk96;
    arg0->unk2C += arg0->unk98;
}
