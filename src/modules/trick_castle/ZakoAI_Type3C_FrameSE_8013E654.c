#include "ctx.h"
#include "zako.h"

typedef struct EntityAnim {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} EntityAnim;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type3C_FrameSE_8013E654(Zako *z, s32 frameA, s32 frameB) {
    s32 frame;

    frame = (u16)z->animFrame - ((EntityAnim *)z->animTable)[z->anim].start;
    if ((frame == frameA) || (frame == frameB)) {
        Obj_PlaySE_80055424(z, 0xB8);
    }
}
