#include "ctx.h"
#include "zako.h"

typedef struct SubStruct {
    u8 unk00[0x24];
    u16 anim9Start;                     // animTable[9].start
} SubStruct;

void ZakoAI_Type6A_StartSwing_8013E804(Zako *z) {
    z->state = 4;
    z->anim = 9;
    z->animFrame = ((SubStruct *)z->animTable)->anim9Start;
}
