#include "ctx.h"

typedef struct Unk801429C0 {
    u8 unk0[0xB];
    u8 unkB;
} Unk801429C0;

extern Unk801429C0 D_801429C0_floorDebris[];

void FinalGet_FloorDebrisClear_801407BC(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        D_801429C0_floorDebris[i].unkB = 0;
    }
}
