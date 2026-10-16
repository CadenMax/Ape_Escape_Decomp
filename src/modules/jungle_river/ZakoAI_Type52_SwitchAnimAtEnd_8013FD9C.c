#include "ctx.h"
#include "zako.h"

typedef struct {
    unsigned short start;
    unsigned short end;
} Animation;

void ZakoAI_Type52_SwitchAnimAtEnd_8013FD9C(Zako *actor, int animation)
{
    if (actor->anim != animation &&
        actor->animFrame == ((Animation *)actor->animTable)[actor->anim].end) {
        actor->anim = animation;
        actor->animFrame = ((Animation *)actor->animTable)[actor->anim].start;
    }
}
