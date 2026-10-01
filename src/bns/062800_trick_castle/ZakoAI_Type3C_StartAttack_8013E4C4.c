#include "ctx.h"
#include "zako.h"

typedef struct SubStruct {
    u16 unk0;
    u16 unk2;
} SubStruct;

void ZakoAI_Type3C_StartAttack_8013E4C4(Zako *z, u8 anim) {
    z->anim = anim;
    z->state = 4;
    z->animFrame = ((SubStruct *)z->animTable)[z->anim].unk0;
    z->flags.w = z->flags.w & ~1;
    z->unk8F = 0;
}
