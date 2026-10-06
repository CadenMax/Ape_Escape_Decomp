#include "ctx.h"
#include "boxer.h"

extern Boxer D_80146380_boxers[2];
extern s32 *D_80135D84_anims;

static inline void init(Boxer *e) {
    e->downTimer = 0;
    e->anim = (u8 *)D_80135D84_anims + *D_80135D84_anims;
    e->animFrame = 0;
    e->altHeadIndex = 0;
}

void Boxing_ResetBoxerAnims_8010A254(void) {
    init(&D_80146380_boxers[0]);
    init(&D_80146380_boxers[1]);
}
