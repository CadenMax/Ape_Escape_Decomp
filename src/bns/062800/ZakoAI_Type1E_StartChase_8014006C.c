#include "ctx.h"
#include "zako.h"

void ZakoAI_Type1E_StartChase_8014006C(Zako *z) {
    z->state = 2;
    z->anim = 0;
    z->animFrame = *z->animTable;
}
