#include "ctx.h"
#include "zako.h"

typedef struct {
    s32 unk00;
    s32 unk04;
} Struct8013F300;

extern void ZakoAI_Type00_GrabPoint_8013F300(Zako *arg0, Struct8013F300 *arg1);
extern s32 Zako_AddGrabHitSphere_80058344(Zako *arg0, Struct8013F300 *arg1, s32 arg2);

void ZakoAI_Type00_AddGrabHitSphere_8013F368(Zako *z) {
    Struct8013F300 pt;

    ZakoAI_Type00_GrabPoint_8013F300(z, &pt);
    z->hit[0] = Zako_AddGrabHitSphere_80058344(z, &pt, 0xC8);
}
