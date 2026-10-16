#include "ctx.h"
#include "zako.h"

typedef struct Entity1 {
    u8 pad0[0x10];
    u16 anim4Start;                     // animTable[4].start
} Entity1;

void ZakoAI_Type56_StartJuggle_8013E7C8(Zako *z) {
    z->turnSpeed = 0x38;
    z->state = 2;
    z->anim = 4;
    z->animFrame = ((Entity1 *)z->animTable)->anim4Start;
}
