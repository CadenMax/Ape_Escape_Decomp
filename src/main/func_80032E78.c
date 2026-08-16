#include "ctx.h"

typedef struct {
    u16 unk0;
    u8 pad[134];
} Struct136;

extern s16 D_800AEC3A;
extern Struct136 *D_800B4DB0;

u16 func_80032E78(void) {
    return D_800B4DB0[D_800AEC3A].unk0;
}
