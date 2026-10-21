#include "ctx.h"
#include "zako.h"

extern void SpecterLand_DropItems_8013D2D0(void *);
extern void ZakoAI_Type5F_Pop_8013D3E4(Zako *);
extern void ZakoAI_Type5F_Explode_8013D43C(Zako *);

void ZakoAI_Type5F_CheckHit_8013D4D8(Zako *z) {
    u32 hit;

    hit = z->contact >> 0x1C;
    if (hit == 0xB) {
        SpecterLand_DropItems_8013D2D0(&z->posX);
        ZakoAI_Type5F_Pop_8013D3E4(z);
        return;
    }

    if (hit == 1) {
        ZakoAI_Type5F_Explode_8013D43C(z);
    }
}
