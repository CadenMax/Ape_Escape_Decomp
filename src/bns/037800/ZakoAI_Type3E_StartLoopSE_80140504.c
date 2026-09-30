#include "ctx.h"

typedef struct Unk80140504 {
    char unk00[0x24];
    char unk24[0x58];
    unsigned char unk7C;
} Unk80140504;

extern int Sound_AddLoopEntry_8008850C(int arg0, int arg1, void *arg2);

void ZakoAI_Type3E_StartLoopSE_80140504(Unk80140504 *arg0) {
    arg0->unk7C = Sound_AddLoopEntry_8008850C(0x70B4, 0x1000, &arg0->unk24);
}
