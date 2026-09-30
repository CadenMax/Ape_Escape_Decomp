#include "ctx.h"
#include "zako.h"

typedef struct SubA {
    u8 unk0[4];
    u16 unk4;
} SubA;

void ZakoAI_Type1F_StartReturn_8013D6CC(Zako *arg0) {
    arg0->state = 4;
    arg0->anim = 1;
    arg0->animFrame = ((SubA *)arg0->animTable)->unk4;
}
