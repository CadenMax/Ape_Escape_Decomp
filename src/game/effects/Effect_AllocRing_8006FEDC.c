#include "ctx.h"

typedef struct UnkStruct800BAFC0 {
    u8 pad0[0xA];
    s16 cx;                             // 0x0A
    s16 cy;                             // 0x0C
    u8 n;                               // 0x0E segment count, 0x10 here
    u8 padF[5];
    s16 angle;                          // 0x14
    u8 pad16[0x38];
    u8 delay;                           // 0x4E start delay
    u8 pad4F[5];
} UnkStruct800BAFC0;

extern u8 D_800B1CB0_ringNext;
extern UnkStruct800BAFC0 D_800BAFC0_rings[];

// Returns the next D_800BAFC0_rings slot (16-slot ring) after resetting n (0x10), delay, cx, cy and angle. Only caller Effect_SpawnRingsStep_80070190.
UnkStruct800BAFC0 *Effect_AllocRing_8006FEDC(void) {
    UnkStruct800BAFC0 *ptr;

    ptr = &D_800BAFC0_rings[D_800B1CB0_ringNext];
    ptr->n = 0x10;
    ptr->delay = 0;
    ptr->cx = 0;
    ptr->cy = 0;
    ptr->angle = 0;
    D_800B1CB0_ringNext = (D_800B1CB0_ringNext + 1) % 16;
    return ptr;
}
