#include "ctx.h"

typedef struct Unk80140504 {
    char unk00[0x24];
    char pos[0x58];                     // starts at Zako.posX (+0x24); only its address is used, as the position the looping sound follows (Sound_AddLoopEntry posPtr); char[0x58] pads up to loopSE
    unsigned char loopSE;               // looping sound slot (Zako +0x7C)
} Unk80140504;

extern int Sound_AddLoopEntry_8008850C(int arg0, int arg1, void *arg2);

void ZakoAI_Type3E_StartLoopSE_80140504(Unk80140504 *z) {
    z->loopSE = Sound_AddLoopEntry_8008850C(0x70B4, 0x1000, &z->pos);
}
