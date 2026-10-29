// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80146380_boxers
#define DECLARES_D_80135D84_anims
#include "ctx.h"
#include "boxer.h"

// Declared as `Boxer D_80146380_boxers[2]` (boxing.h declares `Boxer D_80146380_boxers[]`): the shipped code in this
// file needs it.
extern Boxer D_80146380_boxers[2];

// Declared as `s32 *D_80135D84_anims` (boxing.h declares `u8 *D_80135D84_anims`): the shipped code in this file needs
// it.
extern s32 *D_80135D84_anims;

static inline void init(Boxer *e) {
    e->downTimer = 0;
    e->anim = (u8 *)D_80135D84_anims + *D_80135D84_anims;
    e->animFrame = 0;
    e->altBone2Index = 0;
}

void Boxing_ResetBoxerAnims_8010A254(void) {
    init(&D_80146380_boxers[0]);
    init(&D_80146380_boxers[1]);
}
