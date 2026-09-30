#include "ctx.h"
#include "finalget.h"

extern FinalGetChunk D_801423D8_chunks[];

void FinalGet_ChunksClear_8013D33C(void) {
    s32 i;

    for (i = 0x4F; i >= 0; i--) {
        D_801423D8_chunks[i].life = 0;
    }
}
