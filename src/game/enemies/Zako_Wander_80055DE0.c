#include "ctx.h"

typedef struct Actor Actor;
extern unsigned short D_800AE9D0_rand1;
extern int Zako_IsOutsideArea_80055390(Actor *, int);
extern void Zako_MoveTowardHome_80055694(Actor *, int, int);
extern void Zako_SetRandomDir_80055D48(Actor *, short, short);

int Zako_Wander_80055DE0(Actor *actor, int arg1, int arg2)
{
    if (Zako_IsOutsideArea_80055390(actor, 0) != 0) {
        Zako_MoveTowardHome_80055694(actor, (short)arg1, (short)arg2);
        return 1;
    }

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    if (((D_800AE9D0_rand1 >> 8) & 31) == 0) {
        Zako_SetRandomDir_80055D48(actor, arg1, arg2);
        return 1;
    }

    return 0;
}
