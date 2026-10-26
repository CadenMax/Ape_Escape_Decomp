#include "ctx.h"
#include "zako.h"

typedef struct Actor Actor;
extern unsigned short D_800AE9D0_rand1;

int Zako_Wander_80055DE0(Actor *actor, s16 speed, s16 headingOffset)
{
    if (Zako_IsOutsideArea_80055390((Zako *)actor, 0) != 0) {
        Zako_MoveTowardHome_80055694((Zako *)actor, speed, headingOffset);
        return 1;
    }

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    if (((D_800AE9D0_rand1 >> 8) & 31) == 0) {
        Zako_SetRandomDir_80055D48((Zako *)actor, speed, headingOffset);
        return 1;
    }

    return 0;
}
