#include "ctx.h"

typedef struct {
    unsigned char pad0[0x94];
    short x, y, z, field9A, height;
    unsigned char pad9E[0xC];
    short angle;
} Actor;

extern int func_8002FC40(int);
extern int func_8002FB70(int);
extern short func_80056C78(Actor *, short, short, short);
extern int abs(int);

int func_8013D230(Actor *actor)
{
    int x = (func_8002FC40(actor->angle) * 200) >> 12;
    int z = (func_8002FB70(actor->angle) * 200) >> 12;
    short height = func_80056C78(actor, actor->x + x, 0, actor->z + z);
    if (abs(actor->height - height) > 200) {
        actor->x = 0;
        actor->z = 0;
        return 1;
    }
    return 0;
}
