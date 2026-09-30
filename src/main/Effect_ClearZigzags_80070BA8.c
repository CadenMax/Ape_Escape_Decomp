#include "ctx.h"

typedef struct {
    char pad[0x18];
    u8 unk18;
    char pad2[3];
} Struct800BB900;

extern Struct800BB900 D_800BB900_zigzags[];
extern u8 D_800B213C_zigzagNext;

void Effect_ClearZigzags_80070BA8(void) {
    Struct800BB900 *var_v0;
    s32 var_v1;

    var_v1 = 7;
    var_v0 = D_800BB900_zigzags;
    do {
        var_v0->unk18 = 0;
        var_v1 -= 1;
        var_v0 += 1;
    } while (var_v1 >= 0);
    D_800B213C_zigzagNext = 0;
}
