#include "ctx.h"
#include "zako.h"

typedef struct Entity1 {
    u8 pad0[0x10];
    u16 unk10;
} Entity1;

void ZakoAI_Type56_StartWindup_8013E7C8(Zako *arg0) {
    arg0->turnSpeed = 0x38;
    arg0->state = 2;
    arg0->anim = 4;
    arg0->animFrame = ((Entity1 *)arg0->animTable)->unk10;
}
