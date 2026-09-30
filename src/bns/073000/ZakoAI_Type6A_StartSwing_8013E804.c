#include "ctx.h"
#include "zako.h"

typedef struct SubStruct {
    u8 unk00[0x24];
    u16 unk24;
} SubStruct;

void ZakoAI_Type6A_StartSwing_8013E804(Zako *arg0) {
    arg0->state = 4;
    arg0->anim = 9;
    arg0->animFrame = ((SubStruct *)arg0->animTable)->unk24;
}
