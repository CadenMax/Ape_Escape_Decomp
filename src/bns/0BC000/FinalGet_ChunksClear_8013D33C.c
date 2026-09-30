#include "ctx.h"

typedef struct Unk8013D33C {
    u8 unk0[10];
    u8 unkA;
    u8 unkB;
} Unk8013D33C;

extern Unk8013D33C D_801423D8_chunks[];

void FinalGet_ChunksClear_8013D33C(void) {
    s32 i;

    for (i = 0x4F; i >= 0; i--) {
        D_801423D8_chunks[i].unkA = 0;
    }
}
