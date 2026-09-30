#include "ctx.h"
#include "zako.h"

typedef struct SubStruct {
    u16 unk0;
    u16 unk2;
} SubStruct;

void ZakoAI_Type3C_StartAttack_8013E4C4(Zako *arg0, u8 arg1) {
    arg0->anim = arg1;
    arg0->state = 4;
    arg0->animFrame = ((SubStruct *)arg0->animTable)[arg0->anim].unk0;
    arg0->flags.w = arg0->flags.w & ~1;
    arg0->unk8F = 0;
}
