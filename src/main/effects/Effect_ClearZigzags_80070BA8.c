#include "ctx.h"

typedef struct {
    char pad[0x18];
    u8 unk18;
    char pad2[3];
} Struct800BB900;

extern Struct800BB900 D_800BB900_zigzags[];
extern u8 D_800B213C_zigzagNext;

void Effect_ClearZigzags_80070BA8(void) {
    Struct800BB900 *p;
    s32 i;

    i = 7;
    p = D_800BB900_zigzags;
    do {
        p->unk18 = 0;
        i -= 1;
        p += 1;
    } while (i >= 0);
    D_800B213C_zigzagNext = 0;
}
