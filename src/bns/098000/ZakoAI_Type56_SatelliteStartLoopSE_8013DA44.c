#include "ctx.h"

typedef struct Unk8013DA44 {
    char unk00[0x24];
    s32 unk24;
    char unk28[0x7E - 0x28];
    s8 unk7E;
} Unk8013DA44;

extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);

void ZakoAI_Type56_SatelliteStartLoopSE_8013DA44(Unk8013DA44 *arg0) {
    if (arg0->unk7E == -1) {
        arg0->unk7E = Sound_AddLoopEntry_8008850C(0x70AF, 0x1000, &arg0->unk24);
    }
}
