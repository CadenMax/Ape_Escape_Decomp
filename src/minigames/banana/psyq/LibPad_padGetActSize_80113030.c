#include "ctx.h"

typedef struct S_80113030 {
    u8 unk0[0xE3];
    u8 idCount;                         // entries in idTable (PadInfoMode InfoModeIdTable, b < 0)
    u8 unkE4[5];
    u8 actCount;                        // actuators (PadInfoAct with act < 0)
    u8 pad[2];
    u8 *combSize;                       // bytes the combination lists need
} S_80113030;

// Psy-Q LIBPAD _padGetActSize (0.93 op match to main/mini1/mini2).
u8 *LibPad_padGetActSize_80113030(S_80113030 *p) {
    s32 a;
    s32 b;

    a = ((p->idCount + 1) >> 1) * 4;
    b = (((p->actCount * 5) + 3) & 0xFFC) + 4;
    return (u8 *)(a + b + (s32)p->combSize);
}
