#include "ctx.h"
#include "zako.h"

typedef struct Sub8013DE4C {
    u8 unk00[0x1C];
    u16 anim7Start;                     // animTable[7].start
} Sub8013DE4C;

// Type 0x16 state 4 (throwing): a contact of kind 6 (hit sphere, game-state.md collision types) sends it to state 3 with anim 7.
void ZakoAI_Type16_EndThrowOnContact_8013DE4C(Zako *z) {
    if ((z->contact >> 0x1C) == 6) {
        z->state = 3;
        z->anim = 7;
        z->animFrame = ((Sub8013DE4C *)z->animTable)->anim7Start;
    }
}
