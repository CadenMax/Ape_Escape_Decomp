#include "ctx.h"

typedef struct Unk80141B38 {
    s16 unk0;
    s16 unk2;
} Unk80141B38;

extern Unk80141B38 D_80141B38_snowWind;

void FrozenOcean_SetSnowWind_8013FC18(s16 arg0, s16 arg1) {
    D_80141B38_snowWind.unk0 = arg0;
    D_80141B38_snowWind.unk2 = arg1;
}
