#include "ctx.h"

typedef struct Actor Actor;
extern unsigned short D_800AE9D0;
extern int func_80055390(Actor *, int);
extern void func_80055694(Actor *, int, int);
extern void func_80055D48(Actor *, short, short);

int func_80055DE0(Actor *actor, int arg1, int arg2)
{
    if (func_80055390(actor, 0) != 0) {
        func_80055694(actor, (short)arg1, (short)arg2);
        return 1;
    }
    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    if (((D_800AE9D0 >> 8) & 31) == 0) {
        func_80055D48(actor, arg1, arg2);
        return 1;
    }
    return 0;
}
