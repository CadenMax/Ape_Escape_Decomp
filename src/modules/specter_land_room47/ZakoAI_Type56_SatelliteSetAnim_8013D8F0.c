#include "ctx.h"
#include "amusec1boss.h"

void ZakoAI_Type56_SatelliteSetAnim_8013D8F0(Type56Satellite *state, int animation)
{
    state->anim = animation;
    state->animFrame = state->anims[state->anim].start;
}
