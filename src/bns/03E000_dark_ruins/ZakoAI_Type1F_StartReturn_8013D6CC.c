#include "ctx.h"
#include "zako.h"

typedef struct SubA {
    u8 unk0[4];
    u16 anim1Start;                     // animTable[1].start
} SubA;

void ZakoAI_Type1F_StartReturn_8013D6CC(Zako *self) {
    self->state = 4;
    self->anim = 1;
    self->animFrame = ((SubA *)self->animTable)->anim1Start;
}
