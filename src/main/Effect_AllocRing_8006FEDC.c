#include "ctx.h"

typedef struct UnkStruct800BAFC0 {
    u8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    u8 unkE;
    u8 padF[5];
    s16 unk14;
    u8 pad16[0x38];
    u8 unk4E;
    u8 pad4F[5];
} UnkStruct800BAFC0;

extern u8 D_800B1CB0;
extern UnkStruct800BAFC0 D_800BAFC0[];

// Returns the next D_800BAFC0 slot (16-slot ring) after resetting it. Called by Effect_SpawnRingsStep_80070190.
UnkStruct800BAFC0 *Effect_AllocRing_8006FEDC(void) {
    UnkStruct800BAFC0 *ptr;

    ptr = &D_800BAFC0[D_800B1CB0];
    ptr->unkE = 0x10;
    ptr->unk4E = 0;
    ptr->unkA = 0;
    ptr->unkC = 0;
    ptr->unk14 = 0;
    D_800B1CB0 = (D_800B1CB0 + 1) % 16;
    return ptr;
}
