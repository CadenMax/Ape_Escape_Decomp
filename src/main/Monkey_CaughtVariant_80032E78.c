#include "ctx.h"

typedef struct {
    u16 unk0;
    u8 pad[134];
} Struct136;

extern s16 D_800AEC3A;
extern Struct136 *D_800B4DB0_monParams;

// Param-set word 0 (D_800B4DB0_monParams[id].unk0: 0/0x40/0xC0/0x140, the texture offset and voice variant) of the monkey caught last (D_800AEC3A, set by Monkey_Think on a net hit).
u16 Monkey_CaughtVariant_80032E78(void) {
    return D_800B4DB0_monParams[D_800AEC3A].unk0;
}
