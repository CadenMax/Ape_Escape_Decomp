#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} AnimEntry;

extern void Obj_PlaySE_80055424(Zako *, int);

void ZakoAI_Type00_FlapSE_8013F100(Zako *z) {
    if (z->animFrame == ((AnimEntry *)z->animTable)[z->anim].start + 5) {
        Obj_PlaySE_80055424(z, 0xB2);
    }
}
