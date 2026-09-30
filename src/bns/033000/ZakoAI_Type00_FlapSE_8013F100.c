#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

extern void Obj_PlaySE_80055424(Zako *, int);

void ZakoAI_Type00_FlapSE_8013F100(Zako *arg0) {
    if (arg0->animFrame == ((AnimEntry *)arg0->animTable)[arg0->anim].unk0 + 5) {
        Obj_PlaySE_80055424(arg0, 0xB2);
    }
}
