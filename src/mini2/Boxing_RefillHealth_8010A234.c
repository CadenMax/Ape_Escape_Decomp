#include "ctx.h"

typedef struct Unk80146380 {
    char unk0[0x4C];
    s32 unk4C;
    s32 unk50;
    char unk54[0x874 - 0x54];
    s32 unk874;
    s32 unk878;
} Unk80146380;

extern Unk80146380 D_80146380_boxers;

void Boxing_RefillHealth_8010A234(void) {
    D_80146380_boxers.unk878 = 0x4000;
    D_80146380_boxers.unk874 = 0x4000;
    D_80146380_boxers.unk50 = 0x4000;
    D_80146380_boxers.unk4C = 0x4000;
}
