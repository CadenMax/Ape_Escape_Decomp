#include "ctx.h"
#include "zako.h"

extern void SpecterLand_DropItems_8013D2D0(void *);
extern void ZakoAI_Type5F_Pop_8013D3E4(Zako *);
extern void ZakoAI_Type5F_Explode_8013D43C(Zako *);

void ZakoAI_Type5F_CheckHit_8013D4D8(Zako *arg0) {
    u32 temp;

    temp = arg0->contact >> 0x1C;
    if (temp == 0xB) {
        SpecterLand_DropItems_8013D2D0(&arg0->posX);
        ZakoAI_Type5F_Pop_8013D3E4(arg0);
        return;
    }
    if (temp == 1) {
        ZakoAI_Type5F_Explode_8013D43C(arg0);
    }
}
